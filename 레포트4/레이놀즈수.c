#include <stdio.h>

// Define flow types using enumeration
typedef enum
{
    LAMINAR,
    TRANSITIONAL,
    TURBULENT
} FlowType;

// Define a structure for fluid properties
typedef struct
{
    double density;
    double velocity;
    double diameter;
    double viscosity;
    double reynolds;
    FlowType type;
} Fluid;

int main(void)
{
    // Declare a structure variable
    Fluid fluid;

    // Input fluid properties
    printf("Enter fluid density (kg/m^3): ");
    if (scanf("%lf", &fluid.density) != 1)
        return 1;

    printf("Enter flow velocity (m/s): ");
    if (scanf("%lf", &fluid.velocity) != 1)
        return 1;

    printf("Enter pipe diameter (m): ");
    if (scanf("%lf", &fluid.diameter) != 1)
        return 1;

    printf("Enter dynamic viscosity (Pa*s): ");
    if (scanf("%lf", &fluid.viscosity) != 1)
        return 1;

    // Validate input values
    if (fluid.density <= 0 ||
        fluid.velocity < 0 ||
        fluid.diameter <= 0 ||
        fluid.viscosity <= 0)
    {
        printf("Error: Invalid fluid properties.\n");
        return 1;
    }

    // Calculate the Reynolds number
    fluid.reynolds =
        (fluid.density * fluid.velocity
         * fluid.diameter) / fluid.viscosity;

    // Classify the flow type
    if (fluid.reynolds < 2300)
    {
        fluid.type = LAMINAR;
    }
    else if (fluid.reynolds < 4000)
    {
        fluid.type = TRANSITIONAL;
    }
    else
    {
        fluid.type = TURBULENT;
    }

    // Print fluid properties
    printf("\n===== Fluid Analysis Result =====\n");
    printf("Density: %.2f kg/m^3\n", fluid.density);
    printf("Velocity: %.2f m/s\n", fluid.velocity);
    printf("Diameter: %.4f m\n", fluid.diameter);
    printf("Viscosity: %.6f Pa*s\n", fluid.viscosity);
    printf("Reynolds Number: %.2f\n", fluid.reynolds);

    // Print the classified flow type
    switch (fluid.type)
    {
        case LAMINAR:
            printf("Flow Type: Laminar Flow\n");
            break;

        case TRANSITIONAL:
            printf("Flow Type: Transitional Flow\n");
            break;

        case TURBULENT:
            printf("Flow Type: Turbulent Flow\n");
            break;
    }

    return 0;
}