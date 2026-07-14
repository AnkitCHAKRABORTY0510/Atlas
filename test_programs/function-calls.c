#include <stdio.h>

int square(int x)
{
    return x * x;
}

int cube(int x)
{
    return x * x * x;
}

int main()
{
    int a = square(5);

    int b = cube(a);

    printf("%d\n", b);
}