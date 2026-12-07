#include <stdio.h>
#include <string.h>

struct Record
{
    char type[20];
    float amount;
    char date[20];
};

void addRecord()
{
    struct Record r;
    FILE *fp;

    fp = fopen("expenses.txt", "a");

    if (fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }

    printf("\nEnter type (Income/Expense): ");
    scanf("%19s", r.type);

    if (strcmp(r.type, "Income") != 0 &&
        strcmp(r.type, "Expense") != 0)
    {
        printf("\nInvalid type! Enter Income or Expense.\n");
        fclose(fp);
        return;
    }

    printf("Enter amount: ");
    scanf("%f", &r.amount);

    if (r.amount <= 0)
    {
        printf("\nInvalid amount!\n");
        fclose(fp);
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%19s", r.date);

    fprintf(fp, "%s %.2f %s\n",
            r.type, r.amount, r.date);

    fclose(fp);

    printf("\nRecord added successfully!\n");
}

void viewRecords()
{
    struct Record r;
    FILE *fp;
    int count = 0;

    fp = fopen("expenses.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n========== ALL RECORDS ==========\n");

    while (fscanf(fp, "%19s %f %19s",
                  r.type, &r.amount, r.date) == 3)
    {
        count++;

        printf("\nRecord Number: %d\n", count);
        printf("Type: %s\n", r.type);
        printf("Amount: Rs. %.2f\n", r.amount);
        printf("Date: %s\n", r.date);
    }

    if (count == 0)
    {
        printf("\nNo records found!\n");
    }

    fclose(fp);
}

void deleteRecord()
{
    struct Record r;
    FILE *fp, *temp;
    int recordNo, count = 0;
    int found = 0;

    fp = fopen("expenses.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("\nError creating temporary file!\n");
        fclose(fp);
        return;
    }

    viewRecords();

    printf("\nEnter record number to delete: ");
    scanf("%d", &recordNo);

    if (recordNo <= 0)
    {
        printf("\nInvalid record number!\n");
        fclose(fp);
        fclose(temp);
        remove("temp.txt");
        return;
    }

    rewind(fp);

    while (fscanf(fp, "%19s %f %19s",
                  r.type, &r.amount, r.date) == 3)
    {
        count++;

        if (count == recordNo)
        {
            found = 1;
        }
        else
        {
            fprintf(temp, "%s %.2f %s\n",
                    r.type, r.amount, r.date);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        remove("expenses.txt");
        rename("temp.txt", "expenses.txt");

        printf("\nRecord deleted successfully!\n");
    }
    else
    {
        remove("temp.txt");
        printf("\nRecord number not found!\n");
    }
}

void showSummary()
{
    struct Record r;
    FILE *fp;

    float totalIncome = 0;
    float totalExpense = 0;

    fp = fopen("expenses.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo records found!\n");
        return;
    }

    while (fscanf(fp, "%19s %f %19s",
                  r.type, &r.amount, r.date) == 3)
    {
        if (strcmp(r.type, "Income") == 0)
        {
            totalIncome += r.amount;
        }
        else if (strcmp(r.type, "Expense") == 0)
        {
            totalExpense += r.amount;
        }
    }

    fclose(fp);

    printf("\n========== FINANCIAL SUMMARY ==========\n");

    printf("\nTotal Income: Rs. %.2f", totalIncome);
    printf("\nTotal Expenses: Rs. %.2f", totalExpense);
    printf("\nRemaining Balance: Rs. %.2f\n",
           totalIncome - totalExpense);
}

int main()
{
    int choice;

    do
    {
        printf("\n====================================");
        printf("\n          EXPENSE MANAGER");
        printf("\n====================================");

        printf("\n1. Add Record");
        printf("\n2. View Records");
        printf("\n3. Delete Record");
        printf("\n4. Show Summary");
        printf("\n5. Exit");

        printf("\n\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                addRecord();
                break;

            case 2:
                viewRecords();
                break;

            case 3:
                deleteRecord();
                break;

            case 4:
                showSummary();
                break;

            case 5:
                printf("\nThank you for using Expense Manager!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 5);

    return 0;
}