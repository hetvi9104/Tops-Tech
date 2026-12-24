#include<stdio.h>
#include<string.h>


void swap_ints(int *a, int *b){
    int c;
    c = *a;
    *a = *b;
    *b = c;
    printf("value of a : %d\n", *a);
    printf("value of b : %d\n", *b);
}

void find_most_overdue(int *days, int count, int *position){
    int i;
    *position = 0;
    for(int i=1; i<count; i++){
        if(*(days+i) > *(days+*position)){
            *position = i;
        }
    }
}

struct Date
{
    int day;
    int month;
    int year;
};

struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

void print_book(struct Book b){
    if(strlen(b.member) == 0){
        printf("Id: %d, Title: %s, Status: Available\n", b.id, b.title);
    }
    else{
        printf("Id:%d, Title: %s, Status: Issued, Member: %s, Date: %d/%d/%d\n", b.id, b.title, b.member, b.issue_date.day, b.issue_date.month, b.issue_date.year);
    }
}

void save_register(struct Book b[]){
    
    FILE *fp ;
    fp = fopen("library.txt", "w");

    if(fp == NULL){
        printf("Error opening file\n");
        return;
    }
    else{
        printf("save_register: File openend\n");
        for(int i=0; i<8; i++){
            char member_name[30];
            if(strlen(b[i].member) == 0){
                strcpy(member_name, "-");
            }
            else{
                strcpy(member_name, b[i].member);
            }
            fprintf(fp, "%d %s %s %d %d %d\n", b[i].id, b[i].title, member_name, b[i].issue_date.day, b[i].issue_date.month, b[i].issue_date.year);
        }
        fclose(fp);
        printf("File closed\n");
    } 
}

void load_register(struct Book b[]){

    FILE *fp;
    fp = fopen("library.txt", "r");

    if(fp == NULL){
        printf("File doesnot exist\n");
        return;
    }
    else{
        printf("load_register:File opened\n");

        for(int i=0; i<8; i++){
            int result = fscanf(fp, "%d %s %s %d %d %d\n", &b[i].id, b[i].title, b[i].member, &b[i].issue_date.day, &b[i].issue_date.month, &b[i].issue_date.year);
            if(result != 6){
                break;
            }
            if(strcmp(b[i].member, "-")==0){
                strcpy(b[i].member, "");
            }
        }
        fclose(fp);
        printf("File closed\n");
    }
}

//Session 13 -> Task 3
void write_log(const char *action, int id, int day, int month, int year){
    FILE *fp;
    fp = fopen("library_log.txt", "a");

    if(fp==NULL){
        printf("Error opening file");
        return;
    }
    else{
        printf("write_log: File opened\n");
        fprintf(fp, "%s, Id: %d, Date: %d/%d/%d\n", action, id, day, month, year);
        fclose(fp);
        printf("File closed");
    }
}


void main(){

    char titles[8][30];
    char issued_to[8][30];

    for(int i=0; i<8; i++){
        strcpy(issued_to[i], "");
    }

    //Session 10 - Task 1
    strcpy(titles[0], "Ocean_Notes1");
    strcpy(titles[1], "Ocean_Notes2");
    strcpy(titles[2], "Ocean_Notes3");
    strcpy(titles[3], "Ocean_Notes4");
    strcpy(titles[4], "Ocean_Notes5");
    strcpy(titles[5], "Ocean_Notes6");
    strcpy(titles[6], "Ocean_Notes7");
    strcpy(titles[7], "Ocean_Notes8");

    for(int i=0; i<8; i++){
        printf("Titles: %s - Length: %d\n", titles[i], strlen(titles[i]));
    }

    //Session 10 - Task 2,3
    for(int i=0; i<2; i++){
        char search[30];

        int found = -1 ;
        int shelf = -1;
        printf("Enter title of book to search: ");
        scanf("%29s", search);
        for(int i=0; i<8; i++){
            if(strcasecmp(search, titles[i])==0){
                found = i;
                shelf = i+1;
                break;
            }
        }
        if(found!=-1){
            printf("Found on shelf %d\n", shelf);
            if(strlen(issued_to[found])==0){
                printf("Enter ur name: ");
                scanf("%s", &issued_to[found]);
                printf("%s issued to %s\n", search, issued_to[found]);
            }
            else{
                printf("Already issued to %s\n", issued_to[found]);
            }
        }
        else{
            printf("Not available\n");
        }
    }

    //Session 10 -> Task 4
    char return_title[30];
    int return_found = -1;
    
    printf("Enter return book title: ");
    scanf("%s", &return_title);

    for(int i=0; i<8; i++){
        if(strcasecmp(return_title, titles[i])==0){
            return_found = i;
            break;
        }
    }
    if(return_found != -1){
        if(strlen(issued_to[return_found])>0){
            printf("%s returned successfully to %s\n", titles[return_found], issued_to[return_found]);
            strcpy(issued_to[return_found], "");
        }
        else{
            printf("book is available\n");
        }
    }
    else{
        printf("Book not found\n");
    }
    
    for(int i=0; i<8; i++){
        if(strlen(issued_to[i])== 0){
            printf("%s available\n", titles[i]);
        }
        else{
            printf("%s - %s\n", titles[i], issued_to[i]);
        }
    }
    printf("\n");

    //Session 11 -> Task 1
    int fine_days[8] = {3, 0, 8, 7, 1, 2, 15, 9};
    int *p = fine_days;
    int total_fine=0;

    for(int i=0; i<8; i++){
        printf("%s - %d days\n", titles[i], fine_days[i]);
        total_fine += *(p+i)*2;
    }
    printf("Total fine = %d Rs/-\n", total_fine);

    //Session 11 -> Task 2
    int books_issued = 5;
    int *ptr = &books_issued;

    printf("Value of books_issued: %d\n", books_issued);
    printf("Address of books_issued: %d\n", ptr);
    printf("Value of books_issued through ptr: %d\n", *ptr);

    *ptr = 6;
    printf("Value of books_issued through ptr: %d\n", *ptr);

    //Session 11 -> Task 3
    printf("value of a : %d\n", fine_days[0]);
    printf("value of b : %d\n", fine_days[7]);
    swap_ints(&fine_days[0], &fine_days[7]);
    printf("\n");

    //Session 11 -> Task 4
    int position = 0;
    find_most_overdue(fine_days, 8, &position);

    printf("Book title: %s\n", titles[position]);
    printf("Overdue Days: %d\n", fine_days[position]);
    printf("\n");

    //Session 12 -> Task 1
    struct Book book1 = { 101, "ocean", "hetvi", {12, 12, 2026}};

    printf("Id: %d\n", book1.id);
    printf("Title: %s\n", book1.title);
    printf("Member name: %s\n", book1.member);
    printf("Issued: %d/%d/%d\n", book1.issue_date.day, book1.issue_date.month, book1.issue_date.year);
    printf("\n");

    //Session 12 -> Task 2
    struct Book books[8] = {
        {101, "ocean1", "", {0,0,0}},
        {102, "ocean2", "", {0,0,0}},
        {103, "ocean3", "", {0,0,0}},
        {104, "ocean4", "", {0,0,0}},
        {105, "ocean5", "", {0,0,0}},
        {106, "ocean6", "", {0,0,0}},
        {107, "ocean7", "", {0,0,0}},
        {108, "ocean8", "", {0,0,0}}
    };

    // Session 13 -> Task 2
    load_register(books);

    printf("\n--- Loaded Book Register ---\n");
    for(int i = 0; i < 8; i++){
        print_book(books[i]);
        printf("\n");
    }

    char status[30];
    for(int i=0; i<8; i++){
        if (strlen(books[i].member)==0)
        {
            strcpy(status, "Available");
            printf("Id: %d, Title: %s, Status: %s\n",books[i].id, books[i].title, status);
        }
        else{
            strcpy(status, "Not Available");
            printf("Id: %d, Title: %s, Status: %s, Member: %s\n",books[i].id, books[i].title, status, books[i].member);
        }
    }

    //Session 12 -> Task 3
    int search_id;
    int found = -1;
    char member_name[30];

    printf("Enter book id: \n");
    scanf("%d", &search_id);

    printf("Enter ur name: \n");
    scanf("%s", member_name);

    for(int i=0; i<8; i++){
        if(books[i].id == search_id){
            found = i;
            break;
        }
    }

    if(found!=-1){
        strcpy(books[found].member, member_name);
        printf("Enter issue date: \n");
        printf("Date: \n");
        scanf("%d", &books[found].issue_date.day);
        printf("Month: \n");
        scanf("%d", &books[found].issue_date.month);
        printf("Year: \n");
        scanf("%d", &books[found].issue_date.year);

        printf("Issued: %d, %s, %d/%d/%d\n", books[found].id, books[found].member, books[found].issue_date.day, books[found].issue_date.month, books[found].issue_date.year);
        
    }
    else{
        printf("No such book\n");
    }
    
    //Session 12 -> Task 4
    for(int i=0; i<8; i++){
        print_book(books[i]);
    }

    for(int i=0; i<2; i++){
        int search_id;
        int found = -1;
        char member_name[30];

        printf("Enter book id: \n");
        scanf("%d", &search_id);

        printf("Enter ur name: \n");
        scanf("%s", member_name);

        for(int i=0; i<8; i++){
            if(books[i].id == search_id){
                found = i;
                break;
            }
        }

        if(found!=-1){
            strcpy(books[found].member, member_name);
            printf("Enter issue date: \n");
            printf("Date: \n");
            scanf("%d", &books[found].issue_date.day);
            printf("Month: \n");
            scanf("%d", &books[found].issue_date.month);
            printf("Year: \n");
            scanf("%d", &books[found].issue_date.year);

            printf("Issued: %d, %s, %d/%d/%d\n", books[found].id, books[found].member, books[found].issue_date.day, books[found].issue_date.month, books[found].issue_date.year);
            write_log("Issues", books[found].id, books[found].issue_date.day, books[found].issue_date.month, books[found].issue_date.year);
        }
        else{
            printf("No such book\n");
        } 
    }
    int returnId;
    int returnFound = -1;

    printf("\nEnter book id to return: ");
    scanf("%d", &returnId);

    for(int i=0; i<8; i++){
        if(books[i].id == returnId){
            returnFound = i;
            break;
        }
    }

    if(returnFound != -1){

        write_log("RETURNED", books[found].id, books[found].issue_date.day, books[found].issue_date.month, books[found].issue_date.year);

        strcpy(books[returnFound].member, "");

        books[returnFound].issue_date.day = 0;
        books[returnFound].issue_date.month = 0;
        books[returnFound].issue_date.year = 0;

        printf("Book returned successfully!\n");
    }
    else{
        printf("No such book\n");
    }

    for(int i=0; i<8; i++){
        print_book(books[i]);
    }

    //Session 13 -> Task 1
    save_register(books);

    for(int i=0; i<8; i++){
        print_book(books[i]);
    }

    int choice;
    int search__id;
    int foundd = -1;
    char memberName[30];
    int return_id;
    int return_foundd = -1;

    //Session 13 -> Task 4
    do{
        printf("Menu: \n");
        printf("1. Issue\n");
        printf("2. Return\n");
        printf("3. Show register\n");
        printf("4. Exit\n");   
        
        printf("Enter option number(1/2/3/4) : ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter book ID: ");
                scanf("%d", &search__id);

                for(int i = 0; i < 8; i++)
                {
                    if(books[i].id == search__id)
                    {
                        foundd = i;
                        break;
                    }
                }

                if(foundd == -1)
                {
                    printf("No such book!\n");
                }
                else if(strlen(books[foundd].member) > 0)
                {
                    printf("Already issued to %s\n",
                            books[foundd].member);
                }
                else
                {
                    printf("Enter member name: ");
                    scanf("%29s", memberName);

                    strcpy(books[foundd].member, memberName);

                    printf("Enter issue date:\n");

                    printf("Day: ");
                    scanf("%d", &books[foundd].issue_date.day);

                    printf("Month: ");
                    scanf("%d", &books[foundd].issue_date.month);

                    printf("Year: ");
                    scanf("%d", &books[foundd].issue_date.year);

                    write_log("ISSUED",
                                books[foundd].id,
                                books[foundd].issue_date.day,
                                books[foundd].issue_date.month,
                                books[foundd].issue_date.year);

                    printf("Book issued successfully!\n");
                }
                break;

            case 2:
                printf("Enter book ID to return: ");
                scanf("%d", &return_id);

                for(int i = 0; i < 8; i++)
                {
                    if(books[i].id == return_id)
                    {
                        return_foundd = i;
                        break;
                    }
                }

                if(return_foundd == -1)
                {
                    printf("No such book!\n");
                }
                else if(strlen(books[return_foundd].member) == 0)
                {
                    printf("Book is already available!\n");
                }
                else
                {
                    write_log("RETURNED",
                              books[return_foundd].id,
                              books[return_foundd].issue_date.day,
                              books[return_foundd].issue_date.month,
                              books[return_foundd].issue_date.year);

                    strcpy(books[return_foundd].member, "");

                    books[return_foundd].issue_date.day = 0;
                    books[return_foundd].issue_date.month = 0;
                    books[return_foundd].issue_date.year = 0;

                    printf("Book returned successfully!\n");
                }
                break;
            case 3:
                printf("Show Book register");
                for(int i=0; i<8; i++){
                    print_book(books[i]);
                }
                break;
            case 4:
                save_register(books);
                printf("Exiting the program!");
                break;
            default:
                printf("Invalid choice");
                break;
        }
    }while(choice!=4);
}