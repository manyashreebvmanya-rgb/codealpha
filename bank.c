#include <stdio.h>
#include <string.h>

struct Account {
    int accNo;
    char name[30];
    float balance;
};

int main() {
    struct Account acc;
    int choice, accNo, found;
    float amount;
    FILE *fp;

    while (1) {
        printf("\n====== BANKING SYSTEM ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {

        case 1:
            fp = fopen("bank.dat", "ab");

            if (fp == NULL) {
                printf("Error opening file!\n");
                break;
            }

            printf("Enter Account Number: ");
            scanf("%d", &acc.accNo);

            printf("Enter Name: ");
            scanf(" %[^\n]", acc.name);

            printf("Enter Initial Balance: ");
            scanf("%f", &acc.balance);

            fwrite(&acc, sizeof(struct Account), 1, fp);

            fclose(fp);

            printf("Account Created Successfully!\n");
            break;

        case 2:
            printf("Enter Account Number: ");
            scanf("%d", &accNo);

            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            fp = fopen("bank.dat", "rb+");

            if (fp == NULL) {
                printf("No account records found!\n");
                break;
            }

            found = 0;

            while (fread(&acc, sizeof(struct Account), 1, fp) == 1) {

                if (acc.accNo == accNo) {

                    acc.balance += amount;

                    fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);

                    fwrite(&acc, sizeof(struct Account), 1, fp);

                    printf("Deposit Successful!\n");
                    printf("Current Balance = %.2f\n", acc.balance);

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Account Not Found!\n");

            fclose(fp);
            break;

        case 3:
            printf("Enter Account Number: ");
            scanf("%d", &accNo);

            printf("Enter Withdraw Amount: ");
            scanf("%f", &amount);

            fp = fopen("bank.dat", "rb+");

            if (fp == NULL) {
                printf("No account records found!\n");
                break;
            }

            found = 0;

            while (fread(&acc, sizeof(struct Account), 1, fp) == 1) {

                if (acc.accNo == accNo) {

                    if (acc.balance >= amount) {

                        acc.balance -= amount;

                        fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);

                        fwrite(&acc, sizeof(struct Account), 1, fp);

                        printf("Withdrawal Successful!\n");
                        printf("Current Balance = %.2f\n", acc.balance);

                    } else {

                        printf("Insufficient Balance!\n");
                    }

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Account Not Found!\n");

            fclose(fp);
            break;

        case 4:
            printf("Enter Account Number: ");
            scanf("%d", &accNo);

            fp = fopen("bank.dat", "rb");

            if (fp == NULL) {
                printf("No account records found!\n");
                break;
            }

            found = 0;

            while (fread(&acc, sizeof(struct Account), 1, fp) == 1) {

                if (acc.accNo == accNo) {

                    printf("\n------ ACCOUNT DETAILS ------\n");
                    printf("Account Number : %d\n", acc.accNo);
                    printf("Name           : %s\n", acc.name);
                    printf("Balance        : %.2f\n", acc.balance);

                    found = 1;
                    break;
                }
            }

            if (!found)
                printf("Account Not Found!\n");

            fclose(fp);
            break;

        case 5:
            printf("Thank You for Banking with Us!\n");
            return 0;

        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}