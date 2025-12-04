#include <stdio.h>

void calFuel(int fuel, int consumption, int recharge, int solarBonus,
             int planet, int totalPlanets)
{
    if (fuel <= 0)
    {
        printf("Planet %d: Fuel Remaining = 0\n", planet);
        printf("\nMission Failed: Spacecraft ran out of fuel!\n");
        return;
    }

    if (planet > totalPlanets)
    {
        printf("\nMission Successful: Spacecraft completed the journey!\n");
        return;
    }

    fuel -= consumption;

    if (planet % 2 == 0)
    {
        fuel += recharge;
    }

    if (planet % 4 == 0)
    {
        fuel += solarBonus;
    }

    if (fuel < 0) fuel = 0;
    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);

    calFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main()
{
    int fuel, consumption, recharge, solarBonus, totalPlanets;

    printf("Enter initial fuel: ");
    scanf("%d", &fuel);

    printf("Enter fuel consumption per planet: ");
    scanf("%d", &consumption);

    printf("Enter gravitational recharge amount: ");
    scanf("%d", &recharge);

    printf("Enter solar bonus after every 4th planet: ");
    scanf("%d", &solarBonus);

    printf("Enter total number of planets: ");
    scanf("%d", &totalPlanets);

    printf("\n==========Atg's-Spacecraft Journey Simulation============\n\n");
    calFuel(fuel, consumption, recharge, solarBonus, 1, totalPlanets);

    return 0;
}
