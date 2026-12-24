#include<stdio.h>

#define DAYS 7
#define ITEMS 3

void main(){

    int choice;
    int sold[DAYS][ITEMS] = {0};
    int day;
    int tea_qty = 0;
    int coffee_qty = 0;
    int samosa_qty = 0;
    int price[3] = {10, 15, 12};
    int weekly_revenue;
    int best_day = -1;
    int daily_revenue;
    int best_daily_revenue;
    FILE *fp;
    char file_data[3000];
    int today_revenue;
    int stars;

    fp=fopen("sales.txt", "r");
    if(fp==NULL){
        printf("Sales File does not exist!\n");
    }
    else{
        printf("Sales File exist\n");
        while (fgets(file_data, sizeof(file_data), fp)!=NULL)
        {
            printf("%s", file_data);
        }
        fclose(fp);
        printf("Sales file closed\n");
    }

    do{
        printf("-------Chai Sales-----\n");
        printf("1. Add day's sales\n");
        printf("2. Weekly report\n");
        printf("3. Save\n");
        printf("4. Exit\n");
        printf("5. Bar chart\n");

        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        //Task 1
            printf("Enter 1 to 7 day\n");
            scanf("%d", &day);

            if(day<1 || day>DAYS){
                printf("Invalid input\n");
                break;
            }

            printf("Enter quantity of Tea: ");
            scanf("%d", &tea_qty);

            if(tea_qty<0){
                printf("Invalid input\n");
                break;
            }

            sold[day-1][0] = tea_qty;

            printf("Enter quantity of Coffee: ");
            scanf("%d", &coffee_qty);

            if(coffee_qty<0){
                printf("Invalid input\n");
                break;
            }

            sold[day-1][1] = coffee_qty;

            printf("Enter quantity of Samosa: ");
            scanf("%d", &samosa_qty);

            if(samosa_qty<0){
                printf("Invalid input\n");
                break;
            }

            sold[day-1][2] = samosa_qty;

            break;
        
        case 2:
        //Task 2
            weekly_revenue = 0;
            best_daily_revenue = 0;
            for(int d=0; d<DAYS; d++){
                
                daily_revenue = 0;
                for(int i=0; i<ITEMS; i++){
                    int tea_total_price = 0;
                    int coffee_total_price = 0;
                    int samosa_total_price = 0;

                    if(i==0){
                        tea_total_price = sold[d][i] * price[i];
                        weekly_revenue += tea_total_price; 
                        daily_revenue += tea_total_price;
                        printf("Day:%d Tea:%d Price:%d\n", (d+1), sold[d][i], tea_total_price);
                    }
                    else if(i==1){
                        coffee_total_price = sold[d][i] * price[i];
                        weekly_revenue += coffee_total_price;
                        daily_revenue += coffee_total_price;
                        printf("Day:%d Coffee:%d Price:%d\n", (d+1), sold[d][i], coffee_total_price);
                    }
                    else{
                        samosa_total_price = sold[d][i] * price[i];
                        weekly_revenue += samosa_total_price;
                        daily_revenue += samosa_total_price;
                        printf("Day:%d Samosa:%d Price:%d\n", (d+1), sold[d][i], samosa_total_price);
                    }
                }
                if(best_daily_revenue < daily_revenue){
                    best_day = (d+1);
                    best_daily_revenue = daily_revenue;
                }
            }

            printf("Weekly revenue: %d\n", weekly_revenue);
            printf("Best day: %d Revenue:%d\n", best_day, best_daily_revenue);
            break;

        case 3:
        //Task 3
            fp = fopen("sales.txt", "w");

            if(fp==NULL){
                printf("File does not exist\n");
            }
            else{
                printf("File opened!\n");
                fprintf(fp, "Day\tTea\tCoffee\tSamosa\n");
                for(int d=0; d<DAYS; d++){
                    fprintf(fp, "Day:%d\t", (d+1));
                    for(int i=0; i<ITEMS; i++){
                        fprintf(fp, "%d", sold[d][i]);
                        fprintf(fp, "\t");
                    }
                    fprintf(fp, "\n");
                }
                printf("Data saved successfully\n");
                fclose(fp);
                printf("File closed\n");
            }

            break;

        case 4:
            printf("u selected exit\n");
            choice==4;
            break;

        case 5:
            for(int d=0; d<DAYS; d++){
                today_revenue = 0;
                stars = 0;
                for(int i=0; i<ITEMS; i++){
                   today_revenue += sold[d][i] * price[i]; 
                }
                stars = today_revenue / 20;
                printf("Day:%d Revenue: Rs. %d Stars:", d+1, today_revenue);
                for(int s=0; s<stars; s++){
                    printf("*");
                }
                printf("\n");
            }
            break;

        default:
            printf("Invalid option\n");
            break;
        }

    }while(choice!=4);
}