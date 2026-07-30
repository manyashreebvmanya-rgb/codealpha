#include <stdio.h>

int main()
{
    int a[2][2], b[2][2], sum[2][2], mul[2][2];
    int i, j, k;

    printf("Enter First Matrix (2x2):\n");
    for(i = 0; i < 2; i++)
    {
        for(j = 0; j < 2; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }

    printf("Enter Second Matrix (2x2):\n");
    for(i = 0; i < 2; i++)
    {
        for(j = 0; j < 2; j++)
        {
            scanf("%d", &b[i][j]);
        }
    }

    // Matrix Addition
    printf("\nMatrix Addition:\n");
    for(i = 0; i < 2; i++)
    {
        for(j = 0; j < 2; j++)
        {
            sum[i][j] = a[i][j] + b[i][j];
            printf("%d ", sum[i][j]);
        }
        printf("\n");
    }

    // Matrix Multiplication
    printf("\nMatrix Multiplication:\n");
    for(i = 0; i < 2; i++)
    {
        for(j = 0; j < 2; j++)
        {
            mul[i][j] = 0;

            for(k = 0; k < 2; k++)
            {
                mul[i][j] = mul[i][j] + a[i][k] * b[k][j];
            }

            printf("%d ", mul[i][j]);
        }
        printf("\n");
    }

    // Transpose of First Matrix
    printf("\nTranspose of First Matrix:\n");
    for(i = 0; i < 2; i++)
    {
        for(j = 0; j < 2; j++)
        {
            printf("%d ", a[j][i]);
        }
        printf("\n");
    }

    return 0;
}