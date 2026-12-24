#include<stdio.h>

void main(){

    char t;
    int h;
    int f;

    printf("Enter vehicle type (T-two-wheeler, F-four-wheeler): ");
    scanf("%c", &t);
    printf("Enter Parked hours: ");
    scanf("%d", &h);

    if(t=='T'){
        if(h<=0){
            printf("Invalid input");
        }
        else{
            f=(h-1)*10;
            printf("Fees for Two wheeler parked for %d hours: %d\n", h, f);
        }
    }
    else if(t=='F'){
        if(h<=0){
            printf("Invalid input");
        }
        else{
            f=(h-1)*30;
            printf("Fees for Four wheeler parked for %d hours: %d\n", h, f);
        }
    }
    else{
        printf("Invalid input");
    }
}