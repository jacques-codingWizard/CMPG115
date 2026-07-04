// Surname_StudentNumber

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOANS 30
#define FICTION_AVAILABLE 100
#define NON_FICTION_AVAILABLE 80
#define NAME_LEN 50
#define TYPE_LEN 20

int loanNumber[MAX_LOANS];
char memberName[MAX_LOANS][NAME_LEN];
char bookType[MAX_LOANS][TYPE_LEN];
float loanFee[MAX_LOANS];
int booksBorrowed[MAX_LOANS];
int loanCount = 0;

void displayMenu(void);
void addLoan(void);
void removeLoan(void);
void searchLoan(void);
void updateLoan(void);
void calculateTotalFees(void);
void generateReports(void);
void displayBookAvailability(void);
void displayAllLoans(void);
int findLoanIndex(int number);
int isValidBookType(const char type[]);
void clearInputBuffer(void);

int main(void)
{
    int choice;

    do
    {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice)
        {
            case 1:
                addLoan();
                break;
            case 2:
                removeLoan();
                break;
            case 3:
                searchLoan();
                break;
            case 4:
                updateLoan();
                break;
            case 5:
                calculateTotalFees();
                break;
            case 6:
                generateReports();
                break;
            case 7:
                displayBookAvailability();
                break;
            case 8:
                displayAllLoans();
                break;
            case 9:
                printf("Exiting program. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 9);

    return 0;
}

void displayMenu(void)
{
    printf("\n========== LIBRARY LOAN SYSTEM ==========\n\n");
    printf("1. Add Loan\n");
    printf("2. Remove Loan\n");
    printf("3. Search Loan\n");
    printf("4. Update Loan\n");
    printf("5. Calculate Total Loan Fees\n");
    printf("6. Generate Reports\n");
    printf("7. Display Book Availability\n");
    printf("8. Display All Loans\n");
    printf("9. Exit\n\n");
}

void addLoan(void)
{
    int number;
    int books;
    float fee;
    char type[TYPE_LEN];
    int i;

    if (loanCount >= MAX_LOANS)
    {
        printf("Cannot add loan. Maximum of %d records reached.\n", MAX_LOANS);
        return;
    }

    printf("Enter Loan Number: ");
    scanf("%d", &number);
    clearInputBuffer();

    for (i = 0; i < loanCount; i++)
    {
        if (loanNumber[i] == number)
        {
            printf("Loan number already exists.\n");
            return;
        }
    }

    printf("Enter Member Name: ");
    fgets(memberName[loanCount], NAME_LEN, stdin);
    memberName[loanCount][strcspn(memberName[loanCount], "\n")] = '\0';

    printf("Enter Book Type (Fiction / Non-Fiction): ");
    fgets(type, TYPE_LEN, stdin);
    type[strcspn(type, "\n")] = '\0';

    if (!isValidBookType(type))
    {
        printf("Invalid book type. Only Fiction or Non-Fiction allowed.\n");
        return;
    }

    printf("Enter Loan Fee: ");
    scanf("%f", &fee);
    clearInputBuffer();

    if (fee < 0)
    {
        printf("Loan fee cannot be negative.\n");
        return;
    }

    printf("Enter Number of Books Borrowed: ");
    scanf("%d", &books);
    clearInputBuffer();

    if (books <= 0)
    {
        printf("Number of books must be greater than zero.\n");
        return;
    }

    loanNumber[loanCount] = number;
    strcpy(bookType[loanCount], type);
    loanFee[loanCount] = fee;
    booksBorrowed[loanCount] = books;
    loanCount++;

    printf("Loan added successfully.\n");
}

void removeLoan(void)
{
    int number;
    int index;
    int i;

    if (loanCount == 0)
    {
        printf("No loans to remove.\n");
        return;
    }

    printf("Enter Loan Number to remove: ");
    scanf("%d", &number);
    clearInputBuffer();

    index = findLoanIndex(number);
    if (index == -1)
    {
        printf("Loan not found.\n");
        return;
    }

    for (i = index; i < loanCount - 1; i++)
    {
        loanNumber[i] = loanNumber[i + 1];
        strcpy(memberName[i], memberName[i + 1]);
        strcpy(bookType[i], bookType[i + 1]);
        loanFee[i] = loanFee[i + 1];
        booksBorrowed[i] = booksBorrowed[i + 1];
    }

    loanCount--;
    printf("Loan removed successfully.\n");
}

void searchLoan(void)
{
    int number;
    int index;

    if (loanCount == 0)
    {
        printf("No loans available.\n");
        return;
    }

    printf("Enter Loan Number to search: ");
    scanf("%d", &number);
    clearInputBuffer();

    index = findLoanIndex(number);
    if (index == -1)
    {
        printf("Loan not found.\n");
        return;
    }

    printf("Loan Number: %d\n", loanNumber[index]);
    printf("Member Name: %s\n", memberName[index]);
    printf("Book Type: %s\n", bookType[index]);
    printf("Loan Fee: %.2f\n", loanFee[index]);
    printf("Books Borrowed: %d\n", booksBorrowed[index]);
}

void updateLoan(void)
{
    int number;
    int index;
    float newFee;
    int newBooks;

    if (loanCount == 0)
    {
        printf("No loans to update.\n");
        return;
    }

    printf("Enter Loan Number to update: ");
    scanf("%d", &number);
    clearInputBuffer();

    index = findLoanIndex(number);
    if (index == -1)
    {
        printf("Loan not found.\n");
        return;
    }

    printf("Enter new Loan Fee: ");
    scanf("%f", &newFee);
    clearInputBuffer();

    if (newFee < 0)
    {
        printf("Loan fee cannot be negative.\n");
        return;
    }

    printf("Enter new Number of Books Borrowed: ");
    scanf("%d", &newBooks);
    clearInputBuffer();

    if (newBooks <= 0)
    {
        printf("Number of books must be greater than zero.\n");
        return;
    }

    loanFee[index] = newFee;
    booksBorrowed[index] = newBooks;

    printf("Loan updated successfully.\n");
}

void calculateTotalFees(void)
{
    int i;
    float total = 0.0f;

    if (loanCount == 0)
    {
        printf("No loans available.\n");
        return;
    }

    for (i = 0; i < loanCount; i++)
    {
        total += loanFee[i] * booksBorrowed[i];
    }

    printf("Total Fees = R%.2f\n", total);
}

void generateReports(void)
{
    int i;
    int fictionTotal = 0;
    int nonFictionTotal = 0;

    for (i = 0; i < loanCount; i++)
    {
        if (strcmp(bookType[i], "Fiction") == 0)
        {
            fictionTotal += booksBorrowed[i];
        }
        else if (strcmp(bookType[i], "Non-Fiction") == 0)
        {
            nonFictionTotal += booksBorrowed[i];
        }
    }

    printf("Total Fiction Books Borrowed: %d\n", fictionTotal);
    printf("Total Non-Fiction Books Borrowed: %d\n", nonFictionTotal);
}

void displayBookAvailability(void)
{
    int i;
    int fictionBorrowed = 0;
    int nonFictionBorrowed = 0;
    int remainingFiction;
    int remainingNonFiction;

    for (i = 0; i < loanCount; i++)
    {
        if (strcmp(bookType[i], "Fiction") == 0)
        {
            fictionBorrowed += booksBorrowed[i];
        }
        else if (strcmp(bookType[i], "Non-Fiction") == 0)
        {
            nonFictionBorrowed += booksBorrowed[i];
        }
    }

    remainingFiction = FICTION_AVAILABLE - fictionBorrowed;
    remainingNonFiction = NON_FICTION_AVAILABLE - nonFictionBorrowed;

    printf("Remaining Fiction Books: %d\n", remainingFiction);
    printf("Remaining Non-Fiction Books: %d\n", remainingNonFiction);
}

void displayAllLoans(void)
{
    int i;

    if (loanCount == 0)
    {
        printf("No loans to display.\n");
        return;
    }

    printf("\n| Loan No | Member          | Book Type   | Fee    | Books |\n");
    printf("| ------- | --------------- | ----------- | ------ | ----- |\n");

    for (i = 0; i < loanCount; i++)
    {
        printf("| %-7d | %-15s | %-11s | %6.2f | %5d |\n",
               loanNumber[i],
               memberName[i],
               bookType[i],
               loanFee[i],
               booksBorrowed[i]);
    }
}

int findLoanIndex(int number)
{
    int i;

    for (i = 0; i < loanCount; i++)
    {
        if (loanNumber[i] == number)
        {
            return i;
        }
    }

    return -1;
}

int isValidBookType(const char type[])
{
    return (strcmp(type, "Fiction") == 0 || strcmp(type, "Non-Fiction") == 0);
}

void clearInputBuffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}
