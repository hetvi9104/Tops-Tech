//file name- parking_fee.c
//purpose- understanding errors nd debugging 
//date- 16-12-2026
#include<stdio.h>

void main(){

    //declare variables with their data type
    char vehicle_type;
    int parked_hours;
    int fees;

    //take input from user 
    printf("Enter vehicle type (T-two-wheeler, F-four-wheeler): ");
    scanf("%c", &vehicle_type);
    printf("Enter Parked hours: ");
    scanf("%d", &parked_hours);

    //check vehicle type is 2 wheeler or 4 wheeler
    if(vehicle_type=='T'){
        //check hours are greater than 0 or not 
        if(parked_hours<=0){
            printf("Invalid input");
        }
        else{
            //count fees
            fees=(parked_hours-1)*10;
            printf("Fees for Two wheeler parked for %d hours: %d\n", parked_hours, fees);
        }
    }
    else if(vehicle_type=='F'){
        if(parked_hours<=0){
            printf("Invalid input");
        }
        else{
            fees=(parked_hours-1)*30;
            printf("Fees for Four wheeler parked for %d hours: %d\n", parked_hours, fees);
        }
    }
    else{
        printf("Invalid input");
    }
}