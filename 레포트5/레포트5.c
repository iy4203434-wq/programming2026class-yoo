#include <stdio.h>
#include <math.h>

double calculateEfficiency(double rp, double k)
{
    return 1.0 - 1.0 / pow(rp, (k - 1.0) / k);
}

int main(void)
{
    double rp, k, efficiency;

    printf("Enter pressure ratio: ");
    scanf("%lf", &rp);

    printf("Enter specific heat ratio: ");
    scanf("%lf", &k);

    if (rp <= 1 || k <= 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    efficiency = calculateEfficiency(rp, k);

    printf("\nThermal efficiency: %.2f%%\n",
           efficiency * 100);

    printf("\nPressure Ratio vs Efficiency\n");

    for (int i = 2; i <= 20; i += 2)
    {
        efficiency = calculateEfficiency(i, k);

        printf("%2d : %.2f%%\n",
               i, efficiency * 100);
    }

    return 0;
}