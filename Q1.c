#include <stdio.h>

double calculateRepayment(double loan, double interestRate, int years) {
    if (loan <= 0 || years == 0) {
        return 0;
    }
    double loanWithInterest = loan + (loan * interestRate);
    double installment = 40000;
    double remaining = loanWithInterest - installment;
    if (remaining < 0) remaining = 0;
    printf("Year %d: Remaining loan = %.2f\n", (4 - years), remaining);
    return installment + calculateRepayment(remaining, interestRate, years - 1);
}

int main(){
    calculateRepayment(100000,0.05,3);
    return 0;
}
