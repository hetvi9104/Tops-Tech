#include<stdio.h>

int fare_for(int stops);
void show_fare_chart(void);
void count_passengers(void);
void daily_collection(void);
void show_seat_map(void);
void show_fare_ladder(void);
void print_ticket_border(void);
void print_discounted(int fare);
int highest_of_three(int a, int b, int c);

void main(){

    //Session 8 -> Task 3
    int fare=86;
    print_discounted(fare);
    printf("Original fare in main = %d\n", fare);

    //Session 6 -> Task 3
    int choice;
    do{
        printf("-----Bus Menu-----\n");
        printf("1. Fare chart\n");
        printf("2. Count Passengers\n");
        printf("3. Exit\n");
        printf("4. Daily Collection\n");
        printf("5. Bus seat Map\n");
        printf("6. Fare ladder\n");
        printf("7. Hollow ticket border\n");
        printf("8. Highest of three\n");
        printf("Enter 1/2/3/4/5/6/7/8\n");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
            {
                show_fare_chart();
                break;
            }
                
            case 2:
            {
                count_passengers();
                break;
            }
                

            case 3:
            {
                printf("Exit");
                break;
            }

            case 4:
            {
                daily_collection();
                break;
            }

            case 5:
            {
                show_seat_map();
                break;
            }

            case 6:
            {
                show_fare_ladder();
                break;
            }

            case 7:
            {
                print_ticket_border();
                break;
            }

            case 8:
            {
                //Session 8 -> Task 4
                int highest;
                highest = highest_of_three(14, 86, 30);
                printf("%d\n", highest);
                highest = highest_of_three(22, 22, 10);
                printf("%d\n", highest);
                break;
            }

            default:
            {
                printf("Try again\n");
            }

        }

    }while(choice!=3);

}

int fare_for(int stops){
    return 10+ (4*(stops-1));
}

void show_fare_chart(void){
    //Session-6 ->Task 1
    //Session-8 ->Task 1 
    int stops;
    int fare=0;
    printf("Stops\tFare\n");
    for(stops=1; stops<=20; stops++){
        // Session-6(task 1)
        // fare = 10+ (4*(stops-1));
        // printf("%d\t%d\n",stops, fare);

        //Session-8 ->Task 1
        printf("%d\t%d\n", stops, fare_for(stops));
    }
}

void count_passengers(void){
    //Session-6 -> Task-2
    int passengers;
    int total_passengers=0;

    printf("Enter no. of passesngers at this stop: ");
    scanf("%d", &passengers);

    while(passengers!=0){
        total_passengers += passengers; 
        printf("Enter no. of passesngers at this stop: ");
        scanf("%d", &passengers);
    }

    printf("Total passengers = %d\n", total_passengers);
}

void daily_collection(void){
    //Session 6 -> Task 4
    int tickets_sold=0;
    int fare=0;
    int total=0;
    int highest_fare=0;

    printf("How many tickets were sold\n");
    scanf("%d",&tickets_sold);

    for(int i=1; i<=tickets_sold; i++){
        printf("Write each ticket's fare: ");
        scanf("%d", &fare);

        if(fare>highest_fare){
            highest_fare = fare;
        }

        total += fare;   
    }
    printf("Total = %d\n", total);
    printf("Highest fare = %d\n", highest_fare);

}
void show_seat_map(void){
    //Session 7 -> Task 1,2
    int row;
    int seat;
    printf("Bus seat map:\n");
    for(row=1; row<=10; row++){
        for(seat=0; seat<4; seat++){
            if((row==1 && seat==1) ||(row==3 && seat==2) ||
                (row==5 && seat==0) ||(row==10 && seat==3)){
                    printf("XX ");
            }
            else{
                printf("%d%c ", row, 'A'+seat);
            }
            
            if(seat==1){
                printf("   ");
            }
        }
        printf("\n");
    }
}

void show_fare_ladder(void){
    //Session 7 ->Task 3
    int row;
    int stop;
    int fare;
    printf("Fare ladder\n");
    for(row=1; row<=6; row++){
        for(stop=1; stop<=row; stop++){
            fare = 10 + 4*(stop-1);
            printf("%d  ", fare);
        }
        printf("\n");
    }
}

void print_ticket_border(void){
    //Session 7 -> Task 4
    for(int i=1; i<=5; i++){
        for(int j=1; j<=24; j++){
            if(i==1 || i==5){
                printf("#");
            }
            else{
                if(j==1 || j==24){
                    printf("#");
                }
                else{
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void print_discounted(int fare){
    fare = fare * 75/100;
    printf("Discounted fare: %d\n", fare);
}

int highest_of_three(int a, int b, int c){
    if(a>=b){
        if(a>c){
            return a;
        }
        else{
            return c;
        }
    }
    else{
        if(b>c){
            return b;
        }
        else{
            return c;
        }
    }
}