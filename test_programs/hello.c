// clang -S -emit-llvm ../test_programs/hello.c -o ../test_programs/hello.ll
#include <stdio.h>

int main() {
    int a = 10;
    int b = 20;
    int c = a + b;

    printf("%d\n", c);

    return 0;
}

