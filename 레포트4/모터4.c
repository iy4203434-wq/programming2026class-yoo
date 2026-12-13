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

    double sumV = 0.0, sumI = 0.0, sumP = 0.0;
    double meanV, meanI, meanP;
    double varV = 0.0, varI = 0.0, varP = 0.0;
    double stdV, stdI, stdP;

    // Open the input file
    FILE *inputFile = fopen("motor_data.txt", "r");

    if (inputFile == NULL)
    {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    // Skip the header line
    if (fgets(header, sizeof(header), inputFile) == NULL)
    {
        fclose(inputFile);
        return 1;
    }

    // Read motor data and calculate power
    while (count < MAX_DATA &&
           fscanf(inputFile, " %lf,%lf,%lf",
                  &data[count].time,
                  &data[count].voltage,
                  &data[count].current) == 3)
    {
        data[count].power =
            data[count].voltage * data[count].current;

        sumV += data[count].voltage;
        sumI += data[count].current;
        sumP += data[count].power;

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

    // Calculate means
    meanV = sumV / count;
    meanI = sumI / count;
    meanP = sumP / count;

    // Calculate squared deviations
    for (int i = 0; i < count; i++)
    {
        varV += pow(data[i].voltage - meanV, 2);
        varI += pow(data[i].current - meanI, 2);
        varP += pow(data[i].power - meanP, 2);
    }

    // Calculate population variances
    varV /= count;
    varI /= count;
    varP /= count;

    // Calculate standard deviations
    stdV = sqrt(varV);
    stdI = sqrt(varI);
    stdP = sqrt(varP);

    // Create the output file
    FILE *outputFile = fopen("motor_result.txt", "w");

    if (outputFile == NULL)
    {
        printf("Error: Cannot create output file.\n");
        return 1;
    }

    // Save the table header
    fprintf(outputFile, "===== Motor Data =====\n");
    fprintf(outputFile,
            "Time(s)  Voltage(V)  Current(A)  Power(W)\n");

    // Save motor data and calculated power
    for (int i = 0; i < count; i++)
    {
        fprintf(outputFile,
                "%-9.1f%-12.2f%-12.3f%.4f\n",
                data[i].time,
                data[i].voltage,
                data[i].current,
                data[i].power);
    }

    // Save statistical results
    fprintf(outputFile,
            "\n===== Statistical Results =====\n");

    fprintf(outputFile,
            "Number of Samples: %d\n\n", count);

    // Save voltage statistics
    fprintf(outputFile, "Voltage Mean: %.6f V\n", meanV);
    fprintf(outputFile, "Voltage Variance: %.6f V^2\n", varV);
    fprintf(outputFile, "Voltage Std. Dev.: %.6f V\n\n", stdV);

    // Save current statistics
    fprintf(outputFile, "Current Mean: %.6f A\n", meanI);
    fprintf(outputFile, "Current Variance: %.6f A^2\n", varI);
    fprintf(outputFile, "Current Std. Dev.: %.6f A\n\n", stdI);

    // Save power statistics
    fprintf(outputFile, "Power Mean: %.6f W\n", meanP);
    fprintf(outputFile, "Power Variance: %.6f W^2\n", varP);
    fprintf(outputFile, "Power Std. Dev.: %.6f W\n", stdP);

    // Close the output file
    if (fclose(outputFile) == EOF)
    {
        printf("Error: Failed to save results.\n");
        return 1;
    }

    // Print the completion message
    printf("Results saved to motor_result.txt\n");

    return 0;
}