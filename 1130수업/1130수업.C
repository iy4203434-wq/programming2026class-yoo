#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Sort the array in ascending or descending order
void CalcSortArray(double *arr, int size, int option)
{
    double temp;

    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - 1 - i; j++)
        {
            // Compare adjacent elements
            if ((option == 1 && *(arr + j) > *(arr + j + 1)) ||
                (option == 2 && *(arr + j) < *(arr + j + 1)))
            {
                // Swap two elements
                temp = *(arr + j);
                *(arr + j) = *(arr + j + 1);
                *(arr + j + 1) = temp;
            }
        }
    }
}

// Print all elements of the array
void PrintArray(double *arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        printf("%7.1f ", *(arr + i));
    }

    printf("\n");
}

int main(void)
{
    double arr[SIZE];
    int type;
    int option;

    // Initialize the random seed
    srand((unsigned int)time(NULL));

    // Select the data type
    printf("1. Integer\n");
    printf("2. Real number\n");
    printf("Select: ");
    scanf("%d", &type);

    // Generate random numbers between -100 and 100
    for (int i = 0; i < SIZE; i++)
    {
        if (type == 1)
            arr[i] = rand() % 201 - 100;
        else
            arr[i] = (rand() % 2001 - 1000) / 10.0;
    }

    // Print the original array
    printf("\nOriginal array:\n");
    PrintArray(arr, SIZE);

    // Select the sorting order
    printf("\n1. Ascending\n");
    printf("2. Descending\n");
    printf("Select: ");
    scanf("%d", &option);

    // Sort the array
    CalcSortArray(arr, SIZE, option);

    // Print the sorted array
    printf("\nSorted array:\n");
    PrintArray(arr, SIZE);

    return 0;
}