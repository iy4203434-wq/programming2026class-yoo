#include <stdio.h>
#include <math.h>

#define MAX_DATA 1000

// Define a structure for motor data
typedef struct
{
    double time;
    double voltage;
    double current;
    double power;
} MotorData;

int main(void)
{
    MotorData data[MAX_DATA];
    char header[100];
    int count = 0;

    double sumP = 0.0;
    double meanP;
    double varP = 0.0;
    double stdP;

    // Open the input file
    FILE *inputFile = fopen("motor_data.txt", "r");

    if (inputFile == NULL)
    {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    // Skip the header line
    fgets(header, sizeof(header), inputFile);

    printf("===== Motor Power Data =====\n");
    printf("Time(s)\tVoltage(V)\tCurrent(A)\tPower(W)\n");

    // Read motor data
    while (count < MAX_DATA &&
           fscanf(inputFile, " %lf,%lf,%lf",
                  &data[count].time,
                  &data[count].voltage,
                  &data[count].current) == 3)
    {
        // Calculate power
        data[count].power =
            data[count].voltage * data[count].current;

        // Accumulate power values
        sumP += data[count].power;

        // Print motor data and power
        printf("%.1f\t%.2f\t\t%.3f\t\t%.4f\n",
               data[count].time,
               data[count].voltage,
               data[count].current,
               data[count].power);

        count++;
    }

    // Close the input file
    fclose(inputFile);

    // Check the number of samples
    if (count == 0)
    {
        printf("Error: No data found.\n");
        return 1;
    }

    // Calculate mean power
    meanP = sumP / count;

    // Calculate squared deviations
    for (int i = 0; i < count; i++)
    {
        varP += pow(data[i].power - meanP, 2);
    }

    // Calculate population variance
    varP /= count;

    // Calculate standard deviation
    stdP = sqrt(varP);

    // Print statistical results
    printf("\n===== Power Statistical Results =====\n");
    printf("Number of Samples: %d\n\n", count);

    printf("Power Mean: %.6f W\n", meanP);
    printf("Power Variance: %.6f W^2\n", varP);
    printf("Power Std. Dev.: %.6f W\n", stdP);

    return 0;
}