#include <stdio.h>

int main()
{
    int A[5], B[5], i, x;

    printf("Enter Set A (5 bits): ");
    for(i = 0; i < 5; i++)
        scanf("%d", &A[i]);

    printf("Enter Set B (5 bits): ");
    for(i = 0; i < 5; i++)
        scanf("%d", &B[i]);

    printf("\nUnion: ");
    for(i = 0; i < 5; i++)
        printf("%d", A[i] | B[i]);

    printf("\nIntersection: ");
    for(i = 0; i < 5; i++)
        printf("%d", A[i] & B[i]);

    printf("\nDifference: ");
    for(i = 0; i < 5; i++)
        printf("%d", A[i] & !B[i]);

    printf("\n\nEnter position to add in Set A (1-5): ");
    scanf("%d", &x);
    A[x-1] = 1;

    printf("Set A after Add: ");
    for(i = 0; i < 5; i++)
        printf("%d", A[i]);

    printf("\nEnter position to remove from Set A (1-5): ");
    scanf("%d", &x);
    A[x-1] = 0;

    printf("Set A after Remove: ");
    for(i = 0; i < 5; i++)
        printf("%d", A[i]);

    return 0;
}