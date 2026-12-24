#include<stdio.h>

#define GST_PERCENT 5

int main(){
    //Session 2 -> Task 2, 4
    printf("     XYZ KIRANA STORE       \n");
    printf("         AHMEDABAD          \n");
    printf("   Ph no. +91 1234567890    \n");
    printf("----------------------------\n");
    printf("       TAX INVOICE          \n");
    printf("----------------------------\n");
    printf("  Item\tQuantity\tPrice   \n");
    printf("----------------------------\n");
    printf("   Thank you visit again.   \n");

    //Session 3 -> Task 4
    int customer_id = 11 ;
    float loyalty_points = 34.4;
    char member_class = 'A';
    double discount = 3.4;

    printf("\nCustomer Details\n");
    printf("Customer id = %d\n", customer_id);
    printf("Loyalty points = %.1f\n", loyalty_points);
    printf("Member class = %c\n", member_class);
    printf("Discount = %.2f\n", discount);

    //Session 3 -> Task 1
    char item_code1 = 'A';
    int quantity1 = 2;
    float rate1 = 45.5f;

    char item_code2 = 'B';
    int quantity2 = 1;
    float rate2 = 120.0f;

    char item_code3 = 'C';
    int quantity3 = 3;
    float rate3 = 30.25f;

    printf("\nItem\tQuantuty\tPrice\n");
    printf("%c\t%d\t%f\n", item_code1, quantity1, rate1);
    printf("%c\t%d\t%f\n", item_code2, quantity2, rate2);
    printf("%c\t%d\t%f\n", item_code3, quantity3, rate3);

    //Session 3 -> Task 3
    const float DELIVERY_CHARGE = 20.50f;
    printf("\nBill settings: GST percent = %d, Delivery charge = %.2f, Type = %c, Msg = %s\n", 
            GST_PERCENT, DELIVERY_CHARGE, 'R', "Thank you");

    //Session 4 -> Task 1
    float total1 = quantity1 * rate1;
    float total2 = quantity2 * rate2;
    float total3 = quantity3 * rate3;

    float subtotal = total1 + total2 + total3;
    float gst = subtotal * GST_PERCENT/ 100;
    float grandtotal = subtotal + gst ;

    printf("\nItem 1 Total : %.2f\n", total1);
    printf("Item 2 Total : %.2f\n", total2);
    printf("Item 3 Total : %.2f\n", total3);
    printf("Sub Total : %.2f\n", subtotal);
    printf("Grand Total : %.2f\n", grandtotal);

    //Session 4 -> Task 2
    int cash = 500;
    int change = cash - (int)grandtotal;

    int note100 = change / 100;
    int remaining = change % 100;

    int note50 = remaining / 50;
    remaining = remaining % 50;

    int note10 = remaining / 10;

    printf("\nChange Calculator:\n");
    printf("Cash paid = %d\n", cash);
    printf("Change needed to be given = %d\n", change);
    printf("Rs 100 notes = %d\n", note100);
    printf("Rs 50 notes = %d\n", note50);
    printf("Rs 10 notes = %d\n", note10);

    //Session - 4 -> Task 3
    int free_delivery = subtotal>250 || cash>=grandtotal && quantity1>=3;
    int free_deliveryParanthesis = ( subtotal>250 || cash>=grandtotal ) && quantity1>=3;

    printf("\nFree delivery = %d\n", free_delivery);
    printf("Free delivery parenthesis = %d\n", free_deliveryParanthesis);

    //Session 3 -> Task 2
    float shop_target_float = 1234567.89;
    double shop_target_double = 1234567.89;

    printf("\nfloat value: %.2f\n", shop_target_float);
    printf("double value: %.2f\n", shop_target_double);

    //Session 4 -> Task 4
    int bill_no = 100;
    printf("Bill no(bill_no++): %d\n",bill_no++);
    printf("Bill no(++bill_no): %d\n", ++bill_no);
    
    int stock1 = 20;
    stock1 -= quantity1;
    printf("Stock1: %d\n", stock1);

    stock1--;
    printf("Stock1: %d\n",stock1);

    //Session 5 -> Task 1
    float sub_total;
    float discountt;
    printf("\nEnter subtotal: ");
    scanf("%f", &sub_total);

    if(sub_total<=200){
        discountt = 0;
    }
    else if(sub_total>200 && sub_total<=500){
        discountt = sub_total * 5/100.0;
    }
    else{
        discountt = sub_total * 10/100.0;
    }

    char member;
    printf("\nEnter 'Y' or 'N' whether you are a member or not: \n");
    scanf(" %c", &member);

    if(member=='Y'||member=='y'){
        if(sub_total>300){
            discountt = discountt + 10;
        }
    }

    float gstt;
    float new_sub_total;
    float discounted_grand_total;
    new_sub_total = sub_total - discountt;
    gstt = new_sub_total * GST_PERCENT/100;
    discounted_grand_total = new_sub_total + gstt;

    printf("New subtotal = %.2f\n", new_sub_total);
    printf("New gst = %.2f\n", gstt);
    printf("New Discounted grand total = %.2f\n", discounted_grand_total);

    //Session 5 - Task 3,4
    char itemcode, membership;
    float subTotal, disc;
    int quant;
    printf("\nEnter item code('R'-Rice, 'D'-Dal, 'O'-Oil) : ");
    scanf(" %c", &itemcode);
    printf("Enter quantity: ");
    scanf("%d", &quant);
    printf("Enter Mmebership('Y'-yes, 'N'-no): ");
    scanf(" %c", &membership);

    float rate=0, total=0;

    switch(itemcode){
        case 'R':
                rate=50;
                total = rate*quant;
                printf("Total = %.2f\n", total);
                break;
        
        case 'D':
                rate=30;
                total=rate*quant;
                printf("Total = %.2f\n", total);
                break;

        case 'O':
                rate=80.5;
                total=rate*quant;
                printf("Total = %.2f\n", total);
                break;
        
        default:
                printf("Invalide item code!");
                return 0;
    }

    subTotal = total;
    if(subTotal<=200){
        disc = 0;
    }
    else if(subTotal>200 && subTotal<=500){
        disc = subTotal * 5/100.0;
    }
    else{
        disc = subTotal * 10/100.0;
    }

    if(membership=='Y'||membership=='y'){
        if(subTotal>300){
            disc = disc + 10;
        }
    }

    float gst_final;
    float new_subTotal;
    float discounted_grandTotal;
    new_subTotal = subTotal - disc;
    gst_final = new_subTotal * GST_PERCENT/100;
    discounted_grandTotal = new_subTotal + gst_final;

    printf("New subtotal = %.2f\n", new_subTotal);
    printf("New gst = %.2f\n", gst_final);
    printf("New Discounted grand total = %.2f\n", discounted_grandTotal);

    return 0;
}