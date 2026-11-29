#include <stdio.h>  // Standard input and output
#include <stdlib.h> // Random number functions
#include <time.h>   // Current time function

#define ROLLS 60000  // Number of dice rolls
#define FACES 6     // Number of dice faces
#define STAR_UNIT 1000 // Count represented by one star

int main(void)
{
    int count[FACES] = {0}; // Initialize all counts to zero
    int *p = count;         // Store the first element's address
    int i, j;               // Loop variables

    double expected; // Expected count
    double ratio;    // Occurrence ratio
    double error;    // Percentage error

    // Initialize the random number generator once
    srand((unsigned)time(NULL));

    // Roll the dice and count each face
    for (i = 0; i < ROLLS; i++)
    {
        count[rand() % FACES]++;
    }

    // Calculate the expected count per face
    expected = (double)ROLLS / FACES;

    // Print the simulation information
    printf("Dice roll results: %d rolls\n", ROLLS);
    printf("Expected count: %.1f\n\n", expected);

    // Print the table header
    printf("%4s %8s %10s %10s  %s\n",
           "Face", "Count", "Ratio(%)", "Error(%)",
           "Histogram");

    // Print statistics for each face
    for (i = 0; i < FACES; i++)
    {
        // Calculate the occurrence ratio
        ratio = (double)*(p + i) / ROLLS * 100.0;

        // Calculate the percentage error
        error = (*(p + i) - expected) / expected * 100.0;

        // Print the face, count, ratio and error
        printf("%4d %8d %10.2f %+10.2f  ",
               i + 1, *(p + i), ratio, error);

        // Print one star for each STAR_UNIT count
        for (j = 0; j < *(p + i) / STAR_UNIT; j++)
        {
            printf("*");
        }

        // Move to the next output line
        printf("\n");
    }

    return 0; // Terminate the program
}