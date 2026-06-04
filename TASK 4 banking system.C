#include <stdio.h>
#include <stdlib.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

// Function to create account
void createAccount() {
    FILE *fp;
    struct Account a;

    fp = fopen("bank.dat", "ab");

    printf("\nEnter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);

    fclose(fp);

    printf("Account Created Successfully!\n");
}

// Function to deposit money
void depositMoney() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            a.balance += amount;

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("Amount Deposited Successfully.\n");
            printf("Updated Balance: %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account Not Found!\n");
}

// Function to withdraw money
void withdrawMoney() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;
    float amount;

    fp = fopen("bank.dat", "rb+");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {

            if (a.balance >= amount) {
                a.balance -= amount;

                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);

                printf("Withdrawal Successful.\n");
                printf("Remaining Balance: %.2f\n", a.balance);
            } else {
                printf("Insufficient Balance!\n");
            }

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account Not Found!\n");
}

// Function for balance enquiry
void balanceEnquiry() {
    FILE *fp;
    struct Account a;
    int accNo, found = 0;

    fp = fopen("bank.dat", "rb");

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == accNo) {
            printf("\nAccount Number : %d\n", a.accNo);
            printf("Account Holder : %s\n", a.name);
            printf("Current Balance: %.2f\n", a.balance);

            found = 1;
            break;
        }
    }

    fclose(fp);

    if (!found)
        printf("Account Not Found!\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n==============================");
        printf("\n BANK MANAGEMENT SYSTEM");
        printf("\n==============================");
        printf("\n1. Create Account");
        printf("\n2. Deposit Money");
        printf("\n3. Withdraw Money");
        printf("\n4. Balance Enquiry");
        printf("\n5. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                createAccount();
                break;

            case 2:
                depositMoney();
                break;

            case 3:
                withdrawMoney();
                break;

            case 4:
                balanceEnquiry();
                break;

            case 5:
                printf("Thank You for Using Bank Management System!\n");
                exit(0);

            default:
                printf("Invalid Choice! Please Try Again.\n");
        }
    }

    return 0;
}