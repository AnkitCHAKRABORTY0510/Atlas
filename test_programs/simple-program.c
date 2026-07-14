// clang -S -emit-llvm ../test_programs/simple-program.c -o ../test_programs/simple-program.ll
#include <stdio.h>

int add(int a, int b)
{
    int c = a + b;
    return c;
}

int main()
{
    int x = 10;
    int y = 20;

    int result = add(x, y);

    printf("%d\n", result);

    return 0;
}
