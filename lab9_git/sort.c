#include <stdio.h>
#include <stdlib.h>

int compare_ints(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;

    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}
//комментарий
int main(void) {
    int a[] = {2, 0};

    int arr[] = {42, 7, 19, 3, 25};
    size_t n = sizeof(a) / sizeof(a[0]);
    qsort(a, n, sizeof(int), compare_ints);

    for (size_t i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    return 0;
}
