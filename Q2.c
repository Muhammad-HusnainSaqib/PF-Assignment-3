#include <stdio.h>
void calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets){
    if(fuel <= 0 || planet == totalPlanets){
        return ;
    }
    fuel = fuel - consumption;
    if(planet % 3 == 0){
        fuel +=recharge;
    }
    if(planet % 4 == 0){
        fuel +=solarBonus;
    }
    printf("Planet %d: Fuel Remaining %d\n", planet,fuel);
    planet++;
    calculateFuel(fuel, consumption, recharge, solarBonus, planet, totalPlanets);                                             
}
int main(){
    calculateFuel(100, 4, 2, 10, 1, 30);
    return 0;
}
