#include<stdio.h>
#include<string.h>

struct Booking{
    int id;
    char name[30];
    char phone[11];
    int day;
    float amount;
    float discount;
    float amount_to_be_paid;
    int cancel;
    int slot;
    int hours;
};

struct Booking bookings[300];
int board[7][12];
char days[7][12] = { "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday" };
int count = 0;
int next_id = 101;

void week_board(){
    int i, j;
    

    printf("Week board\n");

    printf("%-12s", "Day");

    for (j = 0; j < 12; j++) {
        printf("%-6d", j + 1);
    }

    printf("\n");

    for (i = 0; i < 7; i++) {

        printf("%-12s", days[i]);

        for (j = 0; j < 12; j++) {

            if (board[i][j] == 0) {
                printf("%-6s", "--");
            }
            else {
                printf("%-6d", board[i][j]);
            }
        }

        printf("\n");
    }
}

void new_booking(){
    struct Booking b;

    int i, rate;
    int available = 1;
    char phone[30];

    printf("\nNew booking\n");

    if (count >= 300) {
        printf("Booking limit reached!\n");
        return;
    }

    printf("Enter day (1-7): ");
    scanf("%d", &b.day);

    printf("Enter starting slot (1-12): ");
    scanf("%d", &b.slot);

    printf("Enter hours (1-3): ");
    scanf("%d", &b.hours);

    if (b.day < 1 || b.day > 7 ||
        b.slot < 1 || b.slot > 12 ||
        b.hours < 1 || b.hours > 3) {

        printf("Invalid booking details!\n");
        return;
    }

    /* Check midnight */

    if (b.slot + b.hours - 1 > 12) {
        printf("Booking cannot go beyond slot 12!\n");
        return;
    }

    /* Check slot availability */

    for (i = 0; i < b.hours; i++) {

        if (board[b.day - 1][b.slot - 1 + i] != 0) {
            available = 0;
        }
    }

    if (available == 0) {
        printf("Slot already booked!\n");
        return;
    }

    /* Get customer details */

    printf("Enter name (one word): ");
    scanf("%29s", b.name);

    printf("Enter phone number: ");
    scanf("%29s", phone);

    if (strlen(phone) != 10) {
        printf("Phone must contain 10 digits!\n");
        return;
    }

    for (i = 0; i < 10; i++) {

        if (phone[i] < '0' || phone[i] > '9') {
            printf("Phone must contain digits only!\n");
            return;
        }
    }

    strcpy(b.phone, phone);

    /* Calculate price */

    b.amount = 0;

    for (i = 0; i < b.hours; i++) {

        if (b.slot + i <= 6) {
            rate = 800;
        }
        else {
            rate = 1200;
        }

        if (b.day == 6 || b.day == 7) {
            rate = rate + 200;
        }

        b.amount = b.amount + rate;
    }

    /* Calculate discount */

    b.discount = 0;

    if (b.hours == 3) {
        b.discount = b.amount * 10 / 100;
    }

    b.amount_to_be_paid = b.amount - b.discount;

    /* Give booking ID */

    b.id = next_id;
    b.cancel = 0;

    bookings[count] = b;

    count++;
    next_id++;

    /* Mark slots as booked */

    for (i = 0; i < b.hours; i++) {
        board[b.day - 1][b.slot - 1 + i] = b.id;
    }

    /* Print receipt */

    printf("\nBOOKING RECEIPT\n");

    printf("Booking ID: %d\n", b.id);
    printf("Name: %s\n", b.name);
    printf("Phone: %s\n", b.phone);
    printf("Day: %s\n", days[b.day - 1]);

    printf("Slots: ");

    for (i = 0; i < b.hours; i++) {
        printf("%d ", b.slot + i);
    }

    printf("\nAmount: Rs. %.2f\n", b.amount);
    printf("Discount: Rs. %.2f\n", b.discount);
    printf("Payable: Rs. %.2f\n", b.amount_to_be_paid);

    printf("Booking successful!\n");
}

void cancel_booking(){
    int id, i;
    int found = -1;

    float fee, refund;

    printf("\n Cancel booking\n");

    printf("Enter booking ID: ");
    scanf("%d", &id);

    /* Find booking */

    for (i = 0; i < count; i++) {

        if (bookings[i].id == id &&
            bookings[i].cancel == 0) {

            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Booking not found!\n");
        return;
    }

    /* Calculate fee and refund */

    fee = bookings[found].amount_to_be_paid * 20 / 100;

    refund = bookings[found].amount_to_be_paid - fee;

    /* Free the slots */

    for (i = 0; i < bookings[found].hours; i++) {

        board[bookings[found].day - 1]
             [bookings[found].slot - 1 + i] = 0;
    }

    bookings[found].cancel = 1;

    printf("Booking cancelled!\n");
    printf("Cancellation fee: Rs. %.2f\n", fee);
    printf("Refund: Rs. %.2f\n", refund);
}

void search_booking(){
    char search[30];

    int i, j;
    int found = 0;

    printf("\nSearch booking\n");

    printf("Enter name or phone: ");
    scanf("%29s", search);

    for (i = 0; i < count; i++) {

        if (bookings[i].cancel == 0) {

            if (strcmp(bookings[i].name, search) == 0 ||
                strcmp(bookings[i].phone, search) == 0) {

                printf("\nBooking ID: %d\n", bookings[i].id);
                printf("Name: %s\n", bookings[i].name);
                printf("Phone: %s\n", bookings[i].phone);
                printf("Day: %s\n", days[bookings[i].day - 1]);

                printf("Slots: ");

                for (j = 0; j < bookings[i].hours; j++) {
                    printf("%d ", bookings[i].slot + j);
                }

                printf("\nPayable: Rs. %.2f\n", bookings[i].amount_to_be_paid);

                found = 1;
            }
        }
    }

    if (found == 0) {
        printf("Booking not found!\n");
    }
}

void day_report(){
    int day;
    int i, j, slot;

    int booked_hours = 0;
    float collection = 0;

    printf("\nDay report\n");

    printf("Enter day (1-7): ");
    scanf("%d", &day);

    if (day < 1 || day > 7) {
        printf("Invalid day!\n");
        return;
    }

    printf("\nBookings for %s\n", days[day - 1]);

    /* Display bookings in slot order */

    for (slot = 1; slot <= 12; slot++) {

        for (i = 0; i < count; i++) {

            if (bookings[i].cancel == 0 &&
                bookings[i].day == day &&
                bookings[i].slot == slot) {

                printf("\nID: %d\n", bookings[i].id);
                printf("Name: %s\n", bookings[i].name);

                printf("Slots: ");

                for (j = 0; j < bookings[i].hours; j++) {
                    printf("%d ", bookings[i].slot + j);
                }

                printf("\nPayable: Rs. %.2f\n", bookings[i].amount_to_be_paid);

                booked_hours = booked_hours + bookings[i].hours;

                collection = collection + bookings[i].amount_to_be_paid;
            }
        }
    }

    printf("\nBooked hours: %d / 12\n", booked_hours);

    printf("Occupancy: %.1f%%\n",
           booked_hours * 100.0 / 12);

    printf("Total collection: Rs. %.2f\n", collection);
}

void save_bookings(){
    FILE *fp;

    int i;

    fp = fopen("bookings.txt", "w");

    if (fp == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %d %d %d %.2f %.2f %.2f %d\n",
            bookings[i].id,
            bookings[i].name,
            bookings[i].phone,
            bookings[i].day,
            bookings[i].slot,
            bookings[i].hours,
            bookings[i].amount,
            bookings[i].discount,
            bookings[i].amount_to_be_paid,
            bookings[i].cancel);
    }

    fclose(fp);
    printf("Bookings saved successfully!\n");
}

void load_bookings(){
    FILE *fp;
    struct Booking b;

    int i;

    fp = fopen("bookings.txt", "r");

    if (fp == NULL) {
        printf("No previous bookings found!\n");
        return;
    }

    while (count < 300 &&
           fscanf(fp, "%d %29s %10s %d %d %d %f %f %f %d",

               &b.id,
               b.name,
               b.phone,
               &b.day,
               &b.slot,
               &b.hours,
               &b.amount,
               &b.discount,
               &b.amount_to_be_paid,
               &b.cancel) == 10) {

        bookings[count] = b;
        count++;

        if (b.id >= next_id) {
            next_id = b.id + 1;
        }

        /* Restore active bookings */

        if (b.cancel == 0 &&
            b.day >= 1 && b.day <= 7 &&
            b.slot >= 1 && b.slot <= 12 &&
            b.hours >= 1 && b.hours <= 3 &&
            b.slot + b.hours - 1 <= 12) {

            for (i = 0; i < b.hours; i++) {
                board[b.day - 1][b.slot - 1 + i] = b.id;
            }
        }
    }

    fclose(fp);

    printf("Previous bookings loaded!\n");
}

void main(){
   int choice;

   load_bookings();
   
   do{
    printf("KICK & BAT TURF\n");
    printf("1. Week board\n");
    printf("2. New Booking\n");
    printf("3. Cancel Booking\n");
    printf("4. Search Booking\n");
    printf("5. Day report\n");
    printf("6. Save and exit\n");

    printf("Enter ur option(1/2/3/4/5/6): ");
    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        week_board();
        break;
    
    case 2:
        new_booking();
        break;
    
    case 3:
        cancel_booking();
        break;
    
    case 4:
        search_booking();
        break;
    
    case 5:
        day_report();
        break;
    
    case 6:
        save_bookings();
        printf("Bookings saved and now exiting!\n");
        break;
    
    default:
        printf("Invalid choice! Enter 1 to 6\n");
        break;
    }
   }while (choice!=6);
   
}