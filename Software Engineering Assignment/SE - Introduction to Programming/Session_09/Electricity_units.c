#include<stdio.h>


#define MONTHS 12
#define HOUSEHOLD 3
void main(){

    //Session 9 -> Task 1
    int monthly_units[MONTHS] = {
        120, 180, 225, 88, 450, 390, 
        235, 124, 345, 378, 400, 80
    };

    int yearly_total_units = 0;
    float average_units = 0;
 
    for(int i=0; i<MONTHS; i++){
        printf("Month %d - Units %d\n", i+1, monthly_units[i]);
        yearly_total_units += monthly_units[i];
    }
    printf("Yearly Total Units = %d\n", yearly_total_units);
    average_units = (float)yearly_total_units/MONTHS;
    printf("Average = %.2f\n", average_units);
    
    //Session 9 -> Task 2
    int highest = monthly_units[0];
    int highest_month = 1;
    int lowest = monthly_units[0];
    int lowest_month = 1;
    int months_above_300 = 0;

    for(int i=1; i<MONTHS; i++){
        if(highest<monthly_units[i]){
            highest = monthly_units[i];
            highest_month = i+1;
        }
        if(lowest>monthly_units[i]){
            lowest = monthly_units[i];
            lowest_month = i+1;
        }
        if(monthly_units[i]>300){
            months_above_300++;
        }
    }
    printf("month: %d for Highest Unit: %d\n", highest_month, highest);
    printf("month: %d for Lowest Unit: %d\n", lowest_month, lowest);
    printf("Total months who crossed 300 units: %d\n", months_above_300);

    //Session 9 -> Task 3
    int society[HOUSEHOLD][MONTHS] = {
        {
            210, 380, 225, 88, 450, 190, 
            325, 114, 435, 338, 200, 180
        }, 
        {
            80, 450, 345, 123, 278, 312,
            420, 123, 321, 432, 421, 134
        },
        {
            120, 180, 225, 88, 450, 390, 
            235, 124, 345, 378, 400, 80
        }
    };

    for(int i=0; i<HOUSEHOLD; i++){
        int total=0;
        for(int j=0; j<MONTHS; j++){
            total += society[i][j];
        }
        printf("Total of household %d : %d\n", i+1, total);
    }

    //Session 9 -> Task 4
    int society_monthly_units = 0;
    int highest_society_usage = 0;
    int highest_society_month = 1;
    
    for(int i=0; i<MONTHS; i++){
        for(int j=0; j<HOUSEHOLD; j++){
            society_monthly_units += society[j][i];
        }
        printf("month:%d - society monthly unit:%d\n", i+1, society_monthly_units);
        if(highest_society_usage<society_monthly_units){
                highest_society_usage = society_monthly_units;
                highest_society_month = i+1;
            }
    }
    printf("Highest society usage: %d - Month:%d\n", highest_society_usage, highest_society_month);
}