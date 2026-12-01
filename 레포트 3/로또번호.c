#include <stdio.h>  // Standard input and output
#include <stdlib.h> // Random number functions
#include <time.h>   // Current time function

#define SIZE 6      // Number of lotto numbers
#define MAX_NUM 45  // Maximum lotto number

int main(void)
{
    int lotto[SIZE]; // Winning numbers
    int user[SIZE];  // User numbers
    int bonus;       // Bonus number
    int num;         // Temporary number
    int duplicate;   // Duplicate check flag
    int temp;        // Temporary variable for swapping
    int match = 0;   // Number of matching numbers
    int bonusMatch = 0; // Bonus match flag
    int i, j;        // Loop variables

    int *p;          // Pointer for printing
    int *pa, *pb;    // Pointers for swapping

    // Initialize the random number generator
    srand((unsigned)time(NULL));

    // Generate six unique winning numbers
    for (i = 0; i < SIZE; i++)
    {
        do
        {
            num = rand() % MAX_NUM + 1;
            duplicate = 0;

            // Check previously generated numbers
            for (j = 0; j < i; j++)
            {
                if (num == lotto[j])
                {
                    duplicate = 1;
                    break;
                }
            }

        } while (duplicate == 1);

        // Store the unique winning number
        lotto[i] = num;
    }

    // Generate a unique bonus number
    do
    {
        bonus = rand() % MAX_NUM + 1;
        duplicate = 0;

        // Compare with all winning numbers
        for (i = 0; i < SIZE; i++)
        {
            if (bonus == lotto[i])
            {
                duplicate = 1;
                break;
            }
        }

    } while (duplicate == 1);

    // Sort winning numbers using bubble sort
    for (i = 0; i < SIZE - 1; i++)
    {
        for (j = 0; j < SIZE - 1 - i; j++)
        {
            // Store the addresses of adjacent elements
            pa = &lotto[j];
            pb = &lotto[j + 1];

            // Swap elements using pointers
            if (*pa > *pb)
            {
                temp = *pa;
                *pa = *pb;
                *pb = temp;
            }
        }
    }

    // Display input instructions
    printf("Enter 6 unique numbers from 1 to 45.\n\n");

    // Read six unique user numbers
    for (i = 0; i < SIZE; i++)
    {
        while (1)
        {
            printf("Number %d: ", i + 1);

            // Read an integer
            if (scanf("%d", &num) != 1)
            {
                int ch;

                // Remove invalid input
                while ((ch = getchar()) != '\n' && ch != EOF)
                {
                }

                // Terminate if the input stream is closed
                if (ch == EOF)
                {
                    return 0;
                }

                printf("Invalid input. Try again.\n");
                continue;
            }

            // Check the valid range
            if (num < 1 || num > MAX_NUM)
            {
                printf("Out of range. Try again.\n");
                continue;
            }

            duplicate = 0;

            // Check previously entered numbers
            for (j = 0; j < i; j++)
            {
                if (num == user[j])
                {
                    duplicate = 1;
                    break;
                }
            }

            // Reject duplicate numbers
            if (duplicate == 1)
            {
                printf("Duplicate number. Try again.\n");
                continue;
            }

            // Store the valid user number
            user[i] = num;
            break;
        }
    }

    // Count matching winning numbers
    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            if (user[i] == lotto[j])
            {
                match++;
                break;
            }
        }

        // Check whether the bonus number matches
        if (user[i] == bonus)
        {
            bonusMatch = 1;
        }
    }

    // Print winning numbers using a pointer
    printf("\nWinning numbers: ");

    for (p = lotto; p < lotto + SIZE; p++)
    {
        printf("%3d", *p);
    }

    // Print the bonus number
    printf(" + Bonus %d\n", bonus);

    // Print the number of matches
    printf("Matching numbers: %d\n", match);

    // Determine the winning rank
    if (match == 6)
    {
        printf("Result: 1st prize\n");
    }
    else if (match == 5 && bonusMatch == 1)
    {
        printf("Result: 2nd prize\n");
    }
    else if (match == 5)
    {
        printf("Result: 3rd prize\n");
    }
    else if (match == 4)
    {
        printf("Result: 4th prize\n");
    }
    else if (match == 3)
    {
        printf("Result: 5th prize\n");
    }
    else
    {
        printf("Result: No prize\n");
    }

    return 0; // Terminate the program
}