#include <stdio.h>

#define MAX_DATA 1000

// Define a structure for motor data
typedef struct
{
    double time;
    double voltage;
    double current;
} MotorData;

int main(void)
{
    // Declare variables
    MotorData data[MAX_DATA];
    char header[100];
    int count = 0;

    // Open the input file
    FILE *inputFile = fopen("motor_data.txt", "r");

    // Check whether the file was opened
    if (inputFile == NULL)
    {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    // Skip the header line
    fgets(header, sizeof(header), inputFile);

    // Print the table header
    printf("Time(s)\tVoltage(V)\tCurrent(A)\n");

    // Read and print motor data
    while (count < MAX_DATA &&
           fscanf(inputFile, " %lf,%lf,%lf",
                  &data[count].time,
                  &data[count].voltage,
                  &data[count].current) == 3)
    {
        printf("%.1f\t%.2f\t\t%.3f\n",
               data[count].time,
               data[count].voltage,
               data[count].current);

        count++;
    }

    // Close the input file
    fclose(inputFile);

    // Print the total number of samples
    printf("\nNumber of Samples: %d\n", count);

    return 0;
}