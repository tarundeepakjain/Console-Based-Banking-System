#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Enumeration for transaction status
enum status
{
    DEBIT,
    CREDIT
};

// Structure for date
struct date
{
    int date;
    int month;
    int year;
};

// Structure for a transaction
struct transaction
{
    struct date d;
    char beneficiary_name[20];
    char beneficiary_account[20];
    char ifsc[15];
    double amount;
    enum status s;
};

// Structure for user information
struct userInfo
{
    int sno;
    char name[20];
    char username[20];
    char password[20];
    char debitCard[20];
    char creditCard[20];
    char accountNo[20];
    int fdAmount;
    char refnumber[20];
    double balance;
    char transactionPwd[20];
    int noOfTransactions;
    struct transaction transactions[50];
};

struct userInfo user;
struct transaction t;

// Function Prototypes
void go(); 
void line(); 
bool login(); 
void fundTransfer(); 
void transactionHistory(); 
void deposits(); 
void cardDetails(); 
void loans(); 
void showDetails(); 
void copyUser(); 
void copyTransactions(); 
void newUser(); 

// Show user details
void showDetails()
{
    printf("\n-> Name: %s\n", user.name);
    printf("\n-> Account number: %s\n", user.accountNo);
    printf("\n-> Current balance: %.2f\n", user.balance);
    printf("\n1. Fund Transfer\n2. Transaction History\n3. Deposits\n4. Card Details\n5. Loans\n6. Logout\nEnter your choice: ");
    int choice;
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
        line();
        fundTransfer();
        line();
        go();
        break;
    case 2:
        line();
        transactionHistory();
        line();
        go();
        break;
    case 3:
        line();
        deposits();
        line();
        go();
        break;
    case 4:
        line();
        cardDetails();
        line();
        go();
        break;
    case 5:
        line();
        loans();
        line();
        go();
        break;
    default:
        exit(1);
    }
}

// Add a new user
void newUser()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             NEW USER REGISTRATION");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    FILE *f = fopen("user.bin", "ab");
    printf("\n->Enter Your Name: ");
    scanf("%s", user.name);
    printf("\n->Enter Account Number: ");
    scanf("%s", user.accountNo);
    printf("\n->Enter Debit Card Number (if none, write N/A): ");
    scanf("%s", user.debitCard);
    printf("\n->Enter Credit Card Number (if none, write N/A): ");
    scanf("%s", user.creditCard);
    printf("\n->Enter Username: ");
    scanf("%s", user.username);
    printf("\n->Enter Login Password: ");
    scanf("%s", user.password);
    printf("\n->Enter Transaction Password: ");
    scanf("%s", user.transactionPwd);
    printf("\n->Enter Balance: ");
    scanf("%lf", &user.balance);
    user.noOfTransactions = 0;
    fwrite(&user, sizeof(user), 1, f);
    fclose(f);
}
// Show card details
void cardDetails()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             YOUR CARD DETAILS");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    printf("\n->Debit Card: %s ", user.debitCard);
    if (strcmp(user.debitCard, "N/A") == 0)
    {
        printf("\nTo apply for Debit Card, press '1': ");
        int apply;
        scanf("%d", &apply);
        if (apply == 1)
        {
            printf("Your request has been submitted.\n");
        }
    }
    printf("\n->Credit Card: %s ", user.creditCard);
    if (strcmp(user.creditCard, "N/A") == 0)
    {
        printf("\nTo apply for Credit Card, press '1': ");
        int apply;
        scanf("%d", &apply);
        if (apply == 1)
        {
            printf("Your request has been submitted.\n");
        }
    }
}
// Show transaction history
void transactionHistory()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             TRANSACTION HISTORY");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    printf("* Only last 50 transactions will be shown. For more please visit your branch.\n");
    printf("\nNo of transactions done till today: %d\n", user.noOfTransactions);
    printf("   DATE  \t  TO\t   A/C\t        AMOUNT\t STATUS\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < user.noOfTransactions && i < 50; i++)
    {
        user.transactions[i].s == DEBIT ?(printf("%02d/%02d/%d\t%s\t%s\t%.2lf\tDEBIT\n", user.transactions[i].d.date, user.transactions[i].d.month, user.transactions[i].d.year,
               user.transactions[i].beneficiary_name, user.transactions[i].beneficiary_account, user.transactions[i].amount)):(printf("%02d/%02d/%d\t%s\t%s\t%.2lf\tCREDIT\n", user.transactions[i].d.date, user.transactions[i].d.month, user.transactions[i].d.year,
               "SELF","", user.transactions[i].amount));
    }

}
// Fund transfer functionality
void fundTransfer()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             IIITV FUND TRANSFER");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    printf("\n->Enter Beneficiary Name (without <space>): ");
    scanf("%s", t.beneficiary_name);
    printf("\n->Enter Beneficiary Account Number: ");
    scanf("%s", t.beneficiary_account);
    printf("\n->Enter IFSC Code: ");
    scanf("%s", t.ifsc);
    printf("\n->Enter Amount: ");
    scanf("%lf", &t.amount);
    printf("\n->Enter Date (DD/MM/YYYY): ");
    scanf("%d %d %d", &t.d.date, &t.d.month, &t.d.year);

    if (t.amount > user.balance)
    {
        printf("\nInsufficient Balance.\n");
    }
    else
    {
        char tId[20];
        printf("\n->Enter Transaction Password: ");
        scanf("%s", tId);
        if (strcmp(tId, user.transactionPwd) == 0)
        {
            user.balance -= t.amount;
            t.s = DEBIT;
            copyUser();
            FILE *f = fopen("user.bin", "wb");
            FILE *temp = fopen("temp.bin", "rb");
            struct userInfo old, new;
            while (fread(&old, sizeof(old), 1, temp) == 1)
            {
                new = old;
                if (strcmp(old.username, user.username) == 0)
                {
                    new.balance -= t.amount;
                    new.transactions[new.noOfTransactions % 50] = t;
                    new.noOfTransactions++;
                    user = new;
                }
                fwrite(&new, sizeof(new), 1, f);
            }
            fclose(temp);
            fclose(f);
            printf("\nTransaction Successful.\n");
        }
        else
        {
            printf("\nInvalid Transaction Password.\n");
        }
    }
}
// Copy all users to a temporary file
void copyUser()
{
    FILE *temp = fopen("temp.bin", "wb");
    FILE *f = fopen("user.bin", "rb");
    struct userInfo s;
    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        fwrite(&s, sizeof(s), 1, temp);
    }
    fclose(temp);
    fclose(f);
}

// Navigation menu
void go()
{
    int choice;
    printf("\n1. Main Menu\n2. Logout\nEnter : ");
    scanf("%d", &choice);
    switch (choice)
    {
    case 1:
        line();
        showDetails();
        break;
    case 2:
        exit(1);
    default:
        printf("\nEnter valid input.");
        line();
        go();
    }
}

// Display a separator line
void line()
{
    printf("\n--------------------------------------------------------------------------------------------------------\n");   
}

// Login functionality
bool login()
{   
    printf("\n======================================================================================================\n");
    printf("                                             *IIITV NET BANKING*");
    printf("\n======================================================================================================\n");
    char username[20];
    char password[20];
    printf("Enter username : ");
    scanf("%s", username);
    printf("Enter password : ");
    scanf("%s", password);
    FILE *f = fopen("user.bin", "rb");
    struct userInfo s;
    while (fread(&s, sizeof(s), 1, f) == 1)
    {
        if (strcmp(s.username, username) == 0 && strcmp(s.password, password) == 0)
        {
            user = s; // Retrieve user data
            fclose(f);
            return true;
        }
    }
    fclose(f);
    return false;
}

// Deposit functionality 
void deposits()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             DEPOSITS");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    printf("\n1. Savings Account Deposit\n2. Fixed Deposit\nEnter your choice: ");
    int choice;
    scanf("%d", &choice);
    if (choice == 1)
    {
        printf("\n-------------------------------------------------------------------------------------------------------\n");
        printf("                                             SAVING ACCOUNT DEPOSIT");
        printf("\n--------------------------------------------------------------------------------------------------------\n");
        printf("->Enter Amount: ");
        scanf("%lf", &t.amount);
        printf("\n->Enter Date (DD/MM/YYYY): ");
        scanf("%d %d %d", &t.d.date, &t.d.month, &t.d.year);
        user.balance += t.amount;
        t.s = CREDIT;
        copyUser();
        FILE *f = fopen("user.bin", "wb");
        FILE *temp = fopen("temp.bin", "rb");
        struct userInfo old, new;
        while (fread(&old, sizeof(old), 1, temp) == 1)
        {
            new = old;
            if (strcmp(old.username, user.username) == 0)
            {
                new.balance += t.amount;
                new.transactions[new.noOfTransactions % 50] = t;
                new.noOfTransactions++;
                user = new;
            }
            fwrite(&new, sizeof(new), 1, f);
        }
        fclose(temp);
        fclose(f);
        printf("\nDeposit Successful.\n");
    }
    else if (choice == 2)
    {
        printf("\n-------------------------------------------------------------------------------------------------------\n");
        printf("                                             FIXED DEPOSIT");
        printf("\n--------------------------------------------------------------------------------------------------------\n");
        printf("->Enter FD Amount: ");
        scanf("%d", &user.fdAmount);
        printf("->Enter Reference Number: ");
        scanf("%s", user.refnumber);
        printf("\nFD Created Successfully.\n");
        copyUser();
        FILE *f = fopen("user.bin", "wb");
        FILE *temp = fopen("temp.bin", "rb");
        while (fread(&user, sizeof(user), 1, temp) == 1)
        {
            fwrite(&user, sizeof(user), 1, f);
        }
        fclose(temp);
        fclose(f);
    }
    else
    {
        printf("\nInvalid Option.\n");
    }
}

// Loan functionality 
void loans()
{
    printf("\n-------------------------------------------------------------------------------------------------------\n");
    printf("                                             IIITV LOANS");
    printf("\n--------------------------------------------------------------------------------------------------------\n");
    int reply1;
    printf("\n1.Home Loan ");
    printf("\n2.Car Loan");
    printf("\n3.Education Loan\n");
    scanf("%d", &reply1);
    if (reply1 == 1)
    {
        printf("\nMaximum Tenure: 30 Years");
        printf("\nRate of Interest: 8.5%% ");
        printf("Maximum Disbursement amount:80,00,000");
        printf("\nEMI for Maximum Tenure:93,525 ");
        printf("\n*EMI may vary according to loan tenure");
        printf("\nTo apply for Home Loan visit your branch \n");
    }
    else if (reply1 == 2)
    {
        printf("\nMaximum Tenure: 10 Years");
        printf("\nRate of Interest:8.7%% ");
        printf("\nEMI for Maximum Tenure:25,012 ");
        printf("\n*EMI may vary according to loan tenure");
        printf("\nTo apply for Car Loan visit your branch \n");
    }
    else if (reply1 == 3)
    {
        printf("\nMaximum Tenure: 20 Years");
        printf("\nRate of Interest:9.15%%");
        printf("Maximum Disbursement amount:17,00,000");
        printf("\nEMI for Maximum Tenure:21,720 ");
        printf("\n*EMI may vary according to loan tenure");
        printf("\nTo apply for Education Loan visit your branch \n");
    }
}


int main()
{
    if (login())
    {
        line();
        showDetails();
    }
    else
    {
        printf("Invalid username or password.\n\nEnter 1 for NEW USER REGISTRATION : ");
        int n;
        scanf("%d", &n);
        if (n == 1)
        {
            newUser();
            printf("\nNew User Created. Please Login Again.");
        }
    }
    return 0;
}






