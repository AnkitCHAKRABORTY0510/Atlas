#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *arr = (int*)malloc(sizeof(int) * 5);

    arr[0] = 10;
    arr[1] = 20;

    printf("%d\n", arr[0]);

    free(arr);

    return 0;
}