// clang -S -emit-llvm ../test_programs/nested-if.c -o ../test_programs/nested-if.ll
#include <stdio.h>

int classify(int x)
{
    if (x > 0)
    {
        if (x % 2 == 0)
            return 1;
        else
            return 2;
    }

    return 0;
}

int main()
{
    printf("%d\n", classify(12));
}