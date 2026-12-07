#define COB_IMPLEMENTATION
#include "cob.h"

#include <stddef.h>
#include <stdio.h>

int is_four(const void *item) { return *(const int *)item == 4 ? 0 : 1; }
int is_five(const void *item) { return *(const int *)item == 5 ? 0 : 1; }

int compare_ints(const void *lhs, const void *rhs)
{
    int l = *(const int *)lhs;
    int r = *(const int *)rhs;
    return (l > r) - (l < r);
}

int main(void)
{
    int *array = NULL;

    ptrdiff_t putted = cob_arrpush(array, 2);
    printf("PUTTED %ld - IS INT\n", putted);

    cob_arrpush(array, 3);
    cob_arrpush(array, 5);

    int popped = cob_arrpop(array);
    printf("POPPED %d\n", popped);

    cob_arrpush(array, 4);
    cob_arrpush(array, 5);

    for (int i = 0; i < cob_arrlen(array); ++i) printf("%d ", array[i]);
    printf("\n");

    cob_arrdel(array, 1);
    for (int i = 0; i < cob_arrlen(array); ++i) printf("%d ", array[i]);
    printf("\n");

    cob_arrdelc(array, is_four);
    for (int i = 0; i < cob_arrlen(array); ++i) printf("%d ", array[i]);
    printf("\n");

    printf("count %d = %zu\n", 4, cob_arrcount(array, is_four));
    printf("index %d = %d\n", 5, cob_arrindex(array, is_five));
    printf("min = %d, max = %d\n", cob_arrmin(array, compare_ints),
           cob_arrmax(array, compare_ints));

    cob_arrfree(array);
}
