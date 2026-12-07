/* cob - v0.0.1 - https://github.com/gabriGutiz/cob.h */

#ifndef COB_H
#define COB_H

#include <stddef.h>
#include <string.h>

#if defined(COB_REALLOC) && !defined(COB_FREE) ||                              \
    !defined(COB_REALLOC) && defined(COB_FREE)
#error "You must define COB_REALLOC and COB_FREE, or neither."
#endif
#if !defined(COB_REALLOC) && !defined(COB_FREE)
#include <stdlib.h>
#define COB_REALLOC(c, p, s) realloc(p, s)
#define COB_FREE(c, p) free(p)
#endif

#ifndef COB_NO_PREFIX
#define COB_NO_PREFIX
#endif // COB_NO_PREFIX

typedef struct {
    size_t length;
    size_t capacity;
} cob_arr_header;

/*
void *cob_arrext(void *a, void *arrext);
void cob_arrsort(void *a, ...);
void *cob_arrsorted(void *a, ...);
void *cob_arrrev(void *a);
*/
void cob_arrfreef(void *a);

#define cob_arrlen(a) ((a) ? (ptrdiff_t)_cob_header(a)->length : 0)
#define cob_arrcap(a) ((a) ? _cob_header(a)->capacity : 0)
#define cob_arrpush(a, v)                                                      \
    ((a) = _cob_arrmaybegrow(a, 1), (a)[_cob_header(a)->length] = (v),         \
     (a)[_cob_header(a)->length++])
#define cob_arrpop(a)                                                          \
    (_cob_header(a)->length--,                                                 \
     (a)[_cob_header(a)->length]) // TODO: arr can be null
#define cob_arrdel(a, p) cob_arrdeln(a, p, 1)
#define cob_arrdeln(a, p, n)                                                   \
    do {                                                                       \
        size_t in = p < 0 ? cob_arrlen(a) + p : p;                             \
        memmove(&a[in], &a[in + n], sizeof *(a) * (cob_arrlen(a) - in - n));   \
        _cob_header(a)->length -= n;                                           \
    } while (0)
#define cob_arrdelc(a, c)                                                      \
    do {                                                                       \
        size_t i = 0;                                                          \
        while (i < (size_t)cob_arrlen(a) && (c)(&(a)[i]) != 0) ++i;            \
        if (i != (size_t)cob_arrlen(a)) cob_arrdel(a, i);                      \
    } while (0)
#define cob_arrcount(a, c) _cob_arrcount((a), sizeof *(a), (c))
#define cob_arrindex(a, c) _cob_arrindex((a), sizeof *(a), (c))
#define cob_arrmin(a, c) ((a)[_cob_arrexti((a), sizeof *(a), (c), 0)])
#define cob_arrmax(a, c) ((a)[_cob_arrexti((a), sizeof *(a), (c), 1)])

#endif // COB_H

#ifdef COB_IMPLEMENTATION

#define _cob_arrgrow(a, l, m) (_cob_arrgrowf(a, sizeof *(a), l, m))
#define _cob_arrmaybegrow(a, n)                                                \
    (!(a) || (size_t)cob_arrlen(a) + (n) > cob_arrcap(a)                       \
         ? _cob_arrgrow(a, n, 0)                                               \
         : (a))

cob_arr_header *_cob_header(void *a) { return (cob_arr_header *)a - 1; }

void *_cob_arrgrowf(void *a, size_t isize, size_t addlen, size_t mincap)
{
    void *b;
    size_t newlen = cob_arrlen(a) + addlen;

    if (newlen > mincap) mincap = newlen;
    if (mincap <= cob_arrcap(a)) return a;
    if (mincap < 2 * cob_arrcap(a)) mincap = 2 * cob_arrcap(a);
    else if (mincap < 10) mincap = 10;

    b = COB_REALLOC(NULL,
                    a ? _cob_header(a) : 0, // TODO: validate realloc success
                    sizeof(cob_arr_header) + isize * mincap);
    b = (char *)b + sizeof(cob_arr_header);
    _cob_header(b)->capacity = mincap;

    if (a == NULL) _cob_header(b)->length = 0;

    return b;
}

size_t _cob_arrcount(void *a, size_t isize, int cmp(const void *))
{
    size_t count = 0;
    for (size_t i = 0; i < (size_t)cob_arrlen(a); ++i)
        if (cmp((const char *)a + i * isize) == 0) ++count;
    return count;
}

int _cob_arrindex(void *a, size_t isize, int cmp(const void *))
{
    size_t i = 0;
    while (i < (size_t)cob_arrlen(a) && cmp((const char *)a + i * isize) != 0)
        ++i;
    return i;
}

/* Comparator: negative if lhs < rhs, zero if equal, positive if lhs > rhs. */
size_t _cob_arrexti(void *a, size_t isize, int cmp(const void *, const void *),
                    int max)
{
    size_t e = 0;
    for (size_t i = 1; i < (size_t)cob_arrlen(a); ++i) {
        int cmp_res =
            cmp((const char *)a + i * isize, (const char *)a + e * isize);
        if (max ? cmp_res > 0 : cmp_res < 0) e = i;
    }
    return e;
}

void cob_arrfree(void *a)
{
    if (a != NULL) COB_FREE(NULL, _cob_header(a));
}

/*
void *cob_arrext(void *a, void *arrext) { exit(1); }

void cob_arrsort(void *a, ...);

void *cob_arrsorted(void *a, ...);

void *cob_arrrev(void *a) { exit(1); }
*/

#endif // COB_IMPLEMENTATION
