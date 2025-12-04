#include<stdio.h>
float totalpayments=0.00;
void calRepayment(int loan,float interestrate,int years)
{
    if(loan==0||years==0)
    {
        return;
    }
    loan=loan+(loan*interestrate);
    float installments=30000.00;
    float pendingloan=loan-installments;
    if(pendingloan<0)
    {
        pendingloan=0;
    }
    printf("Years remaining:%d\nPayment left = %.2f\n",years,pendingloan);
    totalpayments+=installments;
    calRepayment(pendingloan,interestrate,years-1);
}
int main()
{
    int loan=100000;
    float interest=0.05;
    int years=3;
    calRepayment(loan,interest,years);
    printf("\nTotal payments made:%.2f",totalpayments);
}