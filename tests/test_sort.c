#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sort.h"

typedef void (*sort_fn)(int *, long);

typedef struct {
    const char *name;
    sort_fn sort;
} SortCase;

static int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

static int run_case(const SortCase *sort_case, const int *input, size_t length)
{
    int actual[16];
    int expected[16];

    if (length > 16) return 0;

    memcpy(actual, input, length * sizeof(int));
    memcpy(expected, input, length * sizeof(int));
    qsort(expected, length, sizeof(int), compare_ints);

    sort_case->sort(actual, (long)length);

    if (memcmp(actual, expected, length * sizeof(int)) != 0) {
        fprintf(stderr, "FAIL: %s did not sort the test input correctly\n", sort_case->name);
        return 0;
    }
    return 1;
}

int main(void)
{
    const SortCase sorts[] = {
        {"bubble_sort", bubble_sort},
        {"insertion_sort", insertion_sort},
        {"selection_sort", selection_sort},
        {"quick_sort", quick_sort},
        {"merge_sort", merge_sort},
        {"heap_sort", heap_sort}
    };
    const int mixed[] = {5, -2, 9, 0, 5, -10, 3};
    const int sorted[] = {-4, -1, 0, 2, 7, 11};
    const int reversed[] = {11, 7, 2, 0, -1, -4};
    const int duplicates[] = {4, 4, 4, 1, 1, -3, -3};
    const int single[] = {42};
    const int empty[] = {0};
    const size_t sort_count = sizeof(sorts) / sizeof(sorts[0]);
    size_t i;
    int passed = 0;

    for (i = 0; i < sort_count; ++i) {
        int ok = 1;
        ok &= run_case(&sorts[i], mixed, sizeof(mixed) / sizeof(mixed[0]));
        ok &= run_case(&sorts[i], sorted, sizeof(sorted) / sizeof(sorted[0]));
        ok &= run_case(&sorts[i], reversed, sizeof(reversed) / sizeof(reversed[0]));
        ok &= run_case(&sorts[i], duplicates, sizeof(duplicates) / sizeof(duplicates[0]));
        ok &= run_case(&sorts[i], single, sizeof(single) / sizeof(single[0]));
        ok &= run_case(&sorts[i], empty, 0);

        if (ok) {
            printf("PASS: %s\n", sorts[i].name);
            ++passed;
        }
    }

    printf("%d/%zu sorting implementations passed.\n", passed, sort_count);
    return passed == (int)sort_count ? EXIT_SUCCESS : EXIT_FAILURE;
}
