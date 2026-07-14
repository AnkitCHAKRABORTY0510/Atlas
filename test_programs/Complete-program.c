#include <stdio.h>
#include <stdlib.h>

int compute(int *arr, int n)
{
    int sum = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] % 2 == 0)
            sum += arr[i];
        else
            sum -= arr[i];
    }

    return sum;
}

int main()
{
    int numbers[5] = {1,2,3,4,5};

    int result = compute(numbers,5);

    printf("%d\n", result);

    return 0;
}