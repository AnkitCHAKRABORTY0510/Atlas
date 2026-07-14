// clang -S -emit-llvm ../test_programs/while-loop.c -o ../test_programs/while-loop.ll

#include <stdio.h>

int sum(int n)
{
    int i = 0;
    int total = 0;

    while (i < n)
    {
        total += i;
        i++;
    }

    return total;
}

int main()
{
    printf("%d\n", sum(10));
}