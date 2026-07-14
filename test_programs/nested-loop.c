#include <stdio.h>

int main()
{
    int total = 0;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            total += i * j;
        }
    }

    printf("%d\n", total);
}