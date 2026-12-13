#include <stdio.h>
#include <math.h>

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
    MotorData data[MAX_DATA];
    char header[100];
    int count = 0;

    double sumV = 0.0, sumI = 0.0;
    double meanV, meanI;
    double varV = 0.0, varI = 0.0;
    double stdV, stdI;

    // Open the input file
    FILE *inputFile = fopen("motor_data.txt", "r");

    if (inputFile == NULL)
    {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    // Skip the header line
    fgets(header, sizeof(header), inputFile);

    // Read voltage and current data
    while (count < MAX_DATA &&
           fscanf(inputFile, " %lf,%lf,%lf",
                  &data[count].time,
                  &data[count].voltage,
                  &data[count].current) == 3)
    {
        sumV += data[count].voltage;
        sumI += data[count].current;

        count++;
    }

    fclose(inputFile);

    // Check the number of samples
    if (count == 0)
    {
        printf("Error: No data found.\n");
        return 1;
    }

    // Calculate means
    meanV = sumV / count;
    meanI = sumI / count;

    // Calculate squared deviations
    for (int i = 0; i < count; i++)
    {
        varV += pow(data[i].voltage - meanV, 2);
        varI += pow(data[i].current - meanI, 2);
    }

    // Calculate population variances
    varV /= count;
    varI /= count;

    // Calculate standard deviations
    stdV = sqrt(varV);
    stdI = sqrt(varI);

    // Print statistical results
    printf("===== Statistical Results =====\n");
    printf("Number of Samples: %d\n\n", count);

    printf("Voltage Mean: %.6f V\n", meanV);
    printf("Voltage Variance: %.6f V^2\n", varV);
    printf("Voltage Std. Dev.: %.6f V\n\n", stdV);

    printf("Current Mean: %.6f A\n", meanI);
    printf("Current Variance: %.6f A^2\n", varI);
    printf("Current Std. Dev.: %.6f A\n", stdI);

    return 0;
}