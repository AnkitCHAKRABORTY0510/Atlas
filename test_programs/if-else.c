// clang -S -emit-llvm ../test_programs/if-else.c -o ../test_programs/if-else.ll
#include <stdio.h>

int max(int a, int b)
{
    if (a > b)
        return a;
    else
        return b;
}

int main()
{
    int x = 10;
    int y = 20;

    printf("%d\n", max(x, y));

    return 0;
}