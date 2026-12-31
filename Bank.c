#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

#define BANK_NAME "NOOD"
#define BANK_PHONE "9767242795"

#define LENGTH_NAME 100
#define MAX_ACCOUNTS 100
#define LENGTH_PHONE 11
#define LENGTH_ADDRESS 50

#define SAVINGS 1
#define CURRENT 2

#define BRANCH_CODE 10

#define TX_DEPOSIT 1
#define TX_WITHDRAW 2
#define TX_TRANSFER_OUT 3
#define TX_TRANSFER_IN 4

#define ACCOUNTS_FILE "accounts.dat"               // "accounts.dat"
#define TRANSACTIONS_FILE "transactions.dat"       // "transaction.dat"

int nextSerial = 1; // gobal variable.

struct account
{
    int pin, id, age, type;
    char Account_holder_name[LENGTH_NAME], Account_holder_address[LENGTH_ADDRESS], Account_holder_phone[LENGTH_PHONE], Father[LENGTH_NAME], Mother[LENGTH_NAME];
    double balance;
};

struct transaction
{
    int accountId, kind, otherId;
    double amount, balanceAfter;
};

void ClearInput() // throws away everything left on the keyboard line, up to the Enter key
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

// reads a whole line and accepts it only if it is exactly one whole number (rejects "34e" and "abc")
int readInt(int *value)
{
    char line[50];
    char extra;
    if (fgets(line, sizeof line, stdin) == NULL)
    {
        return 0;
    }
    if (strchr(line, '\n') == NULL) // line was too long: throw away the rest
    {
        ClearInput();
    }
    return sscanf(line, "%d %c", value, &extra) == 1; // 1 = a number and nothing after it
}

int readDouble(double *value)
{
    char line[50];
    char extra;
    int ok;
    if (fgets(line, sizeof line, stdin) == NULL)
    {
        return 0;
    }
    if (strchr(line, '\n') == NULL)
    {
        ClearInput();
    }
    ok = sscanf(line, "%lf %c", value, &extra) == 1;
    if (ok && !(*value < 100000000.0)) // nan and inf both fail this test; huge amounts are rejected too
    {
        printf("\nAmount must be a number below Rs 10 Crore.");
        return 0;
    }
    return ok;
}

int Menu()
{
    int choice, ok;
    printf("%22s\n", BANK_NAME);
    printf("----------------------------------------\n");
    printf("%22s\n", "MENU");
    printf("----------------------------------------\n");
    printf("1. CREATE ACCOUNT \n");
    printf("2. DEPOSIT\n");
    printf("3. WITHDRAW\n");
    printf("4. TRANSFER\n");
    printf("5. VIEW ACCOUNT\n");
    printf("6. DELETE ACCOUNT\n");
    printf("7. LIST All\n");
    printf("8. TRANSACTION HISTORY\n");
    printf("9. EXIT\n\n");

    printf("Customer care: %s\n\n", BANK_PHONE);

    printf("Enter your choice to move forward: ");
    ok = readInt(&choice); // ok is 1 if a number was read, 0 if the user typed letters
    if (ok != 1)
    {
        return -1;
    }
    printf("\n");
    return choice;
}

int readPin()
{
    char pin[5];
    int i = 0;
    char ch;
    while (1)
    {
        ch = _getch();
        if (ch >= '0' && ch <= '9' && i < 4)
        {
            pin[i] = ch;
            i++;
            printf("*");
        }
        else if (ch == 8 && i > 0) // 8 = Backspace key
        {
            i--;
            printf("\b \b");
        }
        else if (ch == 13 && i == 4) // 13 = Enter key
        {
            break;
        }
    }
    pin[4] = '\0'; // pin[4] = '\0' marks the end of the text
    printf("\n");
    return atoi(pin); // atoi stands for ASCII to integer. atoi turns "1234" into the number 1234.
}

int isValidPhone(char phone[])
{
    int i;

    if (strlen(phone) != 10) // wrong length -> bad
    {
        printf("Phone number must be exactly 10 digits.\n");
        return 0;
    }

    for (i = 0; i < 10; i++) // check each of the 10 characters
    {
        if (phone[i] < '0' || phone[i] > '9') // not a digit -> bad
        {
            printf("Phone number must be 10 digits number.\n");
            return 0;
        }
    }

    if (phone[0] != '9' || (phone[1] != '7' && phone[1] != '8')) // check whether the number is starting with 98 or 97.
    {
        printf("Phone number should start from 98 or 97.\n");
        return 0;
    }

    return 1; // passed everything -> good
}

int checkDigit(int number)
{
    int sum = 0;
    while (number > 0)
    {
        sum += number % 10;
        number /= 10;
    }
    return sum % 10;
}

int generateId(int type)
{
    int base;
    base = BRANCH_CODE * 100000 + type * 10000 + nextSerial;
    nextSerial++;
    return base * 10 + checkDigit(base);
}

int isValidName(char name[])
{
    int i = 0;
    if (name[0] == '\0') // \0 mean empty.
    {
        return 0;
    }
    for (i = 0; name[i] != '\0'; i++)
    {
        if ((name[i] < 'A' || name[i] > 'Z') && (name[i] < 'a' || name[i] > 'z') && name[i] != ' ')
        {
            return 0;
        }
    }
    return 1;
}

void printHeader(char title[])
{
    system("cls");
    printf("%22s\n", BANK_NAME);
    printf("========================================\n");
    printf("%24s\n", title);
    printf("========================================\n");
}

int readLine(char text[], int size)
{
    if (fgets(text, size, stdin) == NULL)
        return 0;

    if (strchr(text, '\n') == NULL)
    {
        ClearInput();
        return 0;
    }

    text[strcspn(text, "\n")] = '\0';
    return 1;
}

int confirm(char question[])
{
    char ch;
    printf("\n%s (Y/N): ", question);
    while (1)
    {
        ch = _getch();
        if (ch == 'Y' || ch == 'y')
        {
            printf("Yes\n");
            return 1;
        }
        if (ch == 'N' || ch == 'n')
        {
            printf("No\n");
            return 0;
        }
    }
}

int CreateAccount(struct account list[MAX_ACCOUNTS], int count)
{
    int ok;
    char temp[20];

    system("cls");
    printf("%27s\n", BANK_NAME);
    printf("==================================================\n");
    printf("%32s\n", "CREATE ACCOUNT");
    printf("==================================================\n");

    printf("\nNEW ACCOUNT FORM\n");
    printf("--------------------------------------------------\n");

    if (count >= MAX_ACCOUNTS)
    {
        printf("\nWE HAVE REACHED THE MAXIMUM NUMBER OF ACCOUNTS.\n");
        return count;
    }

    while (1)
    {
        printf("\nENTER THE NAME OF ACCOUNT HOLDER: ");

        if (!readLine(list[count].Account_holder_name, LENGTH_NAME))
        {
            printf("Invalid or too long name.\n");
            continue;
        }

        if (isValidName(list[count].Account_holder_name))
            break;

        printf("Name can only have letters and spaces.\n");
    }

    while (1)
    {
        printf("\nENTER YOUR AGE: ");

        ok = readInt(&list[count].age);

        if (ok && list[count].age >= 18 &&
            list[count].age <= 110)
            break;

        printf("Invalid age. Enter age between 18 and 110.\n");
    }

    while (1)
    {
        printf("\nENTER YOUR ADDRESS: ");

        if (readLine(list[count].Account_holder_address,
                     LENGTH_ADDRESS) &&
            list[count].Account_holder_address[0] != '\0')
            break;

        printf("Please enter a valid address.\n");
    }

    while (1)
    {
        printf("\nENTER THE NAME OF ACCOUNT HOLDER'S FATHER: ");

        if (readLine(list[count].Father, LENGTH_NAME) &&
            isValidName(list[count].Father))
            break;

        printf("Name can only have letters and spaces.\n");
    }

    while (1)
    {
        printf("\nENTER THE NAME OF ACCOUNT HOLDER'S MOTHER: ");

        if (readLine(list[count].Mother, LENGTH_NAME) &&
            isValidName(list[count].Mother))
            break;

        printf("Name can only have letters and spaces.\n");
    }

    while (1)
    {
        printf("\nENTER YOUR PHONE NUMBER (10 digits): ");

        if (readLine(temp, sizeof(temp)) && isValidPhone(temp))
        {
            strcpy(list[count].Account_holder_phone, temp);
            break;
        }
    }

    while (1)
    {
        printf("\nACCOUNT TYPE (1 = Savings, 2 = Current): ");

        ok = readInt(&list[count].type);

        if (ok && (list[count].type == SAVINGS ||
                   list[count].type == CURRENT))
            break;

        printf("Invalid choice. Please enter 1 or 2.\n");
    }

    printf("\nENTER YOUR 4 DIGIT PIN FOR FUTURE TRANSACTION: ");
    list[count].pin = readPin();

    list[count].balance = 0;

    system("cls");
    printf("%27s\n", BANK_NAME);
    printf("==================================================\n");
    printf("%32s\n", "ACCOUNT DETAILS");
    printf("==================================================\n");

    printf(" %-15s: %s\n",
           "Holder name", list[count].Account_holder_name);

    printf(" %-15s: %s\n",
           "Father's name", list[count].Father);

    printf(" %-15s: %s\n",
           "Mother's name", list[count].Mother);

    printf(" %-15s: %d\n",
           "Age", list[count].age);

    printf(" %-15s: %s\n",
           "Address", list[count].Account_holder_address);

    printf(" %-15s: %s\n",
           "Phone number", list[count].Account_holder_phone);

    printf(" %-15s: %s\n",
           "Account Type",
           list[count].type == SAVINGS ? "Savings" : "Current");

    printf(" %-15s: Rs %.2lf\n",
           "Total Balance", list[count].balance);

    printf("==================================================\n");

    if (!confirm("Confirm account creation"))
    {
        printf("\nNew account not created.\n");
        return count;
    }

    list[count].id = generateId(list[count].type);

    system("cls");
    printf("\n");
    printf("==================================================\n");
    printf("              ACCOUNT CREATED SUCCESSFULLY\n");
    printf("==================================================\n");
    printf("Account ID : %d\n", list[count].id);

    printf("Account has been created in the name of %s.\n",
           list[count].Account_holder_name);

    printf("==================================================\n");
    printf("\nThank you!");

    return count + 1;
}

void listAccounts(struct account list[MAX_ACCOUNTS], int count) // List All
{
    system("cls");

    int i = 0;
    char balText[30];
    double total = 0;
    if (count == 0)
    {
        printf("No Accounts Yet.\n\n");
    }
    else
    {
        printf("%40s\n", BANK_NAME);
        printf("------------------------------------------------------------------------------\n");
        // %-8s  -> ID column: 8 characters wide, left-aligned
        // %-30s -> name column: 30 characters wide, left-aligned
        // %10s  -> balance column: 10 characters wide, right-aligned
        printf("%-10s %-30s %-20s %14s \n\n", "ID", "ACCOUNT HOLDER", "TYPE", "BALANCE");
        printf("------------------------------------------------------------------------------\n");
        for (i = 0; i < count; i++)
        {
            sprintf(balText, "Rs %.2lf", list[i].balance); // builds the text "Rs <balance>" inside balText (sprintf writes into a variable instead of the screen)
            printf("%-10d %-30s %-20s %14s\n", list[i].id, list[i].Account_holder_name, list[i].type == SAVINGS ? "Savings" : "Current", balText);
            total = total + list[i].balance;
        }
        printf("------------------------------------------------------------------------------\n");
        printf("Total accounts : %d\n", count);
        printf("Total balance  : Rs %.2lf\n", total);
    }
    printf("\n");
}

int findAccount(struct account list[MAX_ACCOUNTS], int count, int id)
{
    for (int i = 0; i < count; i++)
    {
        if (list[i].id == id)
        {
            return i;
        }
    }
    return -1; // -1 works as "not Found" and -1 can never be real slot.
}

int Login(struct account list[MAX_ACCOUNTS], int count)
{
    int id, slot, attempt, pin, ok;
    if (count == 0)
    {
        printf("\nNo account found.\n");
        return -1;
    }

    printf("\nEnter Your Account id: ");
    ok = readInt(&id); // ok is 1 only if a number was typed
    if (ok != 1)
    {
        printf("\nInvalid input.\n");
        return -1;
    }

    if (id % 10 != checkDigit(id / 10))
    {
        printf("\nInvalid Account id\n");
        return -1;
    }

    slot = findAccount(list, count, id);
    if (slot == -1)
    {
        printf("\nAccount not found\n");
        return -1;
    }

    for (attempt = 1; attempt <= 3; attempt++)
    {
        if (attempt > 1)
        {
            system("cls");
            printf("Account ID: %d\n", id);
        }
        printf("\nEnter your Pin: ");
        pin = readPin();

        if (pin == list[slot].pin)
        {
            return slot;
        }
        printf("\nWrong PIN. You have %d attempts left.\n", 3 - attempt);
        if (attempt < 3)
        {
            printf("Press any key to try again...");
            _getch();
        }
    }
    printf("\nToo many wrong attempts.\n");
    return -1;
}

void Viewaccount(struct account list[MAX_ACCOUNTS], int count)
{
    system("cls");
    printf("%22s\n", BANK_NAME);
    printf("========================================\n");
    printf("%26s\n", "VIEW ACCOUNT");
    printf("========================================\n");
    int slot = Login(list, count);
    if (slot == -1)
    {
        return;
    }
    system("cls");
    printf("%27s\n", BANK_NAME);
    printf("==================================================\n");
    printf("%32s\n", "ACCOUNT DETAILS");
    printf("==================================================\n");
    printf(" %-15s: %d\n", "Account ID", list[slot].id);
    printf(" %-15s: %s\n", "Holder name", list[slot].Account_holder_name);
    printf(" %-15s: %s\n", "Father's name", list[slot].Father);
    printf(" %-15s: %s\n", "Mother's name", list[slot].Mother);
    printf(" %-15s: %d\n", "Age", list[slot].age);
    printf(" %-15s: %s\n", "Address", list[slot].Account_holder_address);
    printf(" %-15s: %s\n", "Phone number", list[slot].Account_holder_phone);
    printf(" %-15s: %s\n", "Account Type", list[slot].type == SAVINGS ? "Savings" : "Current");
    printf(" %-15s: Rs %.2lf\n", "Total Balance", list[slot].balance);
    printf("==================================================");
}

void addTransaction(int accountId, int kind, double amount, double balanceAfter, int otherId)
{
    struct transaction t;
    FILE *fp;
    fp = fopen(TRANSACTIONS_FILE, "ab");
    if (fp == NULL)
    {
        printf("No data found.\n");
        return;
    }
    t.accountId = accountId;
    t.kind = kind;
    t.amount = amount;
    t.balanceAfter = balanceAfter;
    t.otherId = otherId;
    fwrite(&t, sizeof(struct transaction), 1, fp);
    fclose(fp);
}

void Deposit(struct account list[MAX_ACCOUNTS], int count)
{
    double amount;
    int ok;
    printHeader("DEPOSIT");
    int slot;
    slot = Login(list, count);
    if (slot == -1)
    {
        return;
    }
    system("cls");
    printf("\nACCOUNT INFORMATION\n");
    printf("------------------------------------------------\n");
    printf("Account ID       : %d\n", list[slot].id);
    printf("Account Holder   : %s\n",
           list[slot].Account_holder_name);
    printf("Current Balance  : Rs %.2lf\n",
           list[slot].balance);

    printf("\nDEPOSIT DETAILS\n");
    printf("------------------------------------------------\n");
    printf("Enter Amount     : Rs ");

    ok = readDouble(&amount);

    if (!ok || amount <= 0 ||
        amount >= 100000000.0 - list[slot].balance)
    {
        printf("\n  Invalid deposit amount.\n");
        return;
    }

    printf("\nDeposit Amount   : Rs %.2lf\n", amount);
    printf("New Balance      : Rs %.2lf\n",
           list[slot].balance + amount);

    if (!confirm("\nConfirm deposit"))
    {
        printf("\nDeposit cancelled.\n");
        return;
    }

    list[slot].balance += amount;

    addTransaction(list[slot].id, TX_DEPOSIT,
                   amount, list[slot].balance, 0);

    printf("\n--------------------------------------------------\n");
    printf("               DEPOSIT SUCCESSFUL               \n");
    printf("--------------------------------------------------\n");
    printf("New Balance : Rs %.2lf\n", list[slot].balance);
}

void Withdraw(struct account list[MAX_ACCOUNTS], int count)
{
    double amount;
    int ok;
    printHeader("WITHDRAW");
    int slot;
    slot = Login(list, count);
    if (slot == -1)
    {
        return;
    }
    system("cls");
    printf("\nACCOUNT INFORMATION\n");
    printf("------------------------------------------------\n");
    printf("Account ID      : %d\n", list[slot].id);
    printf("Account Holder  : %s\n",
           list[slot].Account_holder_name);
    printf("Available Balance: Rs %.2lf\n",
           list[slot].balance);

    printf("\nWITHDRAWAL DETAILS\n");
    printf("------------------------------------------------\n");
    printf("Enter Amount    : Rs ");

    ok = readDouble(&amount);

    if (!ok || amount <= 0)
    {
        printf("\nInvalid amount.\n");
        return;
    }

    if (amount > list[slot].balance)
    {
        printf("\nInsufficient balance.\n");
        return;
    }

    printf("\nWithdrawal Amount: Rs %.2lf\n", amount);
    printf("Remaining Balance: Rs %.2lf\n",
           list[slot].balance - amount);

    if (!confirm("\nConfirm withdrawal"))
    {
        printf("\nWithdrawal cancelled.\n");
        return;
    }

    list[slot].balance -= amount;

    addTransaction(list[slot].id, TX_WITHDRAW,
                   amount, list[slot].balance, 0);

    printf("\n--------------------------------------------------\n");
    printf("              WITHDRAWAL SUCCESSFUL             \n");
    printf("--------------------------------------------------\n");
    printf("New Balance : Rs %.2lf\n", list[slot].balance);
}

void Transfer(struct account list[MAX_ACCOUNTS], int count)
{
    char ch;
    int fromslot, ok, toId, toslot;
    double amount;
    printHeader("TRANSFER");
    if (count < 2)
    {
        printf("\nThere should be at least two account to transfer.\n");
        return;
    }
    fromslot = Login(list, count);
    if (fromslot == -1)
    {
        return;
    }
    if (list[fromslot].balance < 10)
    {
        printf("\nYou must have at least Rs 10 to transfer.\n");
        return;
    }

    printf("Sender Balance: Rs %.2lf\n", list[fromslot].balance);
    printf("\nEnter receiver account id: ");
    ok = readInt(&toId);
    if (ok != 1)
    {
        printf("Invalid input\n");
        return;
    }
    if (toId % 10 != checkDigit(toId / 10))
    {
        printf("Invalid account id\n");
        return;
    }
    toslot = findAccount(list, count, toId);
    if (toslot == -1)
    {
        printf("Account not found.\n");
        return;
    }
    if (fromslot == toslot)
    {
        printf("You can't transfer to your same account.\n");
        return;
    }
    printf("Transferring to: %s\n", list[toslot].Account_holder_name);
    printf("\nEnter the amount to transfer: Rs ");
    ok = readDouble(&amount);
    if (ok != 1)
    {
        printf("\nNot a number.\n");
        return;
    }
    if (amount <= 0)
    {
        printf("\nMust have more than 0.\n");
        return;
    }
    if (amount > list[fromslot].balance)
    {
        printf("\nInsufficient Balance.\n");
        return;
    }

    system("cls");
    printf("--------------------------------------------------\n");
    printf("               TRANSFER SUMMARY                 \n");
    printf("--------------------------------------------------\n");

    printf("FROM ACCOUNT   : %d\n", list[fromslot].id);
    printf("SENDER         : %s\n",
           list[fromslot].Account_holder_name);

    printf("\nTO ACCOUNT     : %d\n", list[toslot].id);
    printf("RECEIVER       : %s\n",
           list[toslot].Account_holder_name);

    printf("\nTRANSFER AMOUNT: Rs %.2lf\n", amount);

    printf("SENDER BALANCE : Rs %.2lf\n",
           list[fromslot].balance - amount);

    printf("--------------------------------------------------\n");

    if (amount >= 100000000.0 - list[toslot].balance)
    {
        printf("\nReceiver balance limit exceeded.\n");
        return;
    }

    if (!confirm("Confirm this transfer"))
    {
        printf("\nTransfer cancelled.\n");
        return;
    }

    list[fromslot].balance -= amount;
    list[toslot].balance += amount;

    addTransaction(list[fromslot].id, TX_TRANSFER_OUT,
                   amount, list[fromslot].balance,
                   list[toslot].id);

    addTransaction(list[toslot].id, TX_TRANSFER_IN,
                   amount, list[toslot].balance,
                   list[fromslot].id);

    printf("\n--------------------------------------------------\n");
    printf("               TRANSFER SUCCESSFUL              \n");
    printf("--------------------------------------------------\n");

    printf("Sender Balance   : Rs %.2lf\n",
           list[fromslot].balance);

    printf("Receiver Balance : Rs %.2lf\n",
           list[toslot].balance);
}

int deleteAccount(struct account list[MAX_ACCOUNTS], int count)
{
    int slot;
    int pin;

    system("cls");
    printf("%22s\n", BANK_NAME);
    printf("========================================\n");
    printf("%27s\n", "DELETE ACCOUNT");
    printf("========================================\n");

    printf("\n");
    printf("ACCOUNT VERIFICATION\n");
    printf("----------------------------------------\n");

    slot = Login(list, count);

    if (slot == -1)
    {
        printf("\nAccount verification failed.\n");
        return count;
    }

    system("cls");
    printf("%22s\n", BANK_NAME);
    printf("========================================\n");
    printf("%27s\n", "DELETE ACCOUNT");
    printf("========================================\n");

    printf("\nACCOUNT DETAILS\n");
    printf("----------------------------------------\n");
    printf("Account ID      : %d\n", list[slot].id);
    printf("Account Holder  : %s\n",
           list[slot].Account_holder_name);
    printf("Account Type    : %s\n",
           list[slot].type == SAVINGS ? "Savings" : "Current");
    printf("Current Balance : Rs %.2lf\n",
           list[slot].balance);
    printf("----------------------------------------\n");

    if (list[slot].balance > 0.00)
    {
        printf("\nACCOUNT CANNOT BE DELETED.\n");
        printf("Please withdraw or transfer the remaining\n");
        printf("balance before deleting this account.\n");

        return count;
    }

    printf("\nSECURITY VERIFICATION\n");
    printf("Enter your PIN again: ");

    pin = readPin();

    if (pin != list[slot].pin)
    {
        printf("\n\nIncorrect PIN.\n");
        printf("Account deletion cancelled.\n");
        return count;
    }

    printf("\n\nWARNING: THIS ACTION CANNOT BE UNDONE.\n");
    printf("Account ID : %d\n", list[slot].id);
    printf("Holder     : %s\n", list[slot].Account_holder_name);

    if (!confirm("Are you sure you want to delete this account?"))
    {
        printf("\nAccount deletion cancelled.\n");
        return count;
    }

    for (int i = slot; i < count - 1; i++)
    {
        list[i] = list[i + 1];
    }

    printf("\n");
    printf("----------------------------------------\n");
    printf("     ACCOUNT DELETED SUCCESSFULLY\n");
    printf("----------------------------------------\n");

    return count - 1;
}

void saveData(struct account list[MAX_ACCOUNTS], int count)
{
    FILE *fp;
    fp = fopen(ACCOUNTS_FILE, "wb");
    if (fp == NULL)
    {
        printf("Could not save data.\n");
        return;
    }
    fwrite(&count, sizeof(int), 1, fp);
    fwrite(&nextSerial, sizeof(int), 1, fp);
    fwrite(list, sizeof(struct account), count, fp);
    fclose(fp);
}

int loadData(struct account list[MAX_ACCOUNTS])
{
    int count;
    FILE *fp;
    fp = fopen(ACCOUNTS_FILE, "rb");
    if (fp == NULL)
    {
        return 0;
    }
    if (fread(&count, sizeof(int), 1, fp) != 1)
    {
        fclose(fp);
        return -1;
    }
    if (fread(&nextSerial, sizeof(int), 1, fp) != 1)
    {
        fclose(fp);
        return -1;
    }
    if (count < 0 || count > MAX_ACCOUNTS)
    {
        fclose(fp);
        return -1;
    }
    if ((int)fread(list, sizeof(struct account), count, fp) != count)
    // (int) converts fread's result to a normal int, so it can be compared with count without a warning
    {
        fclose(fp);
        return -1;
    }
    fclose(fp);
    return count;
}

void showHistory(struct account list[MAX_ACCOUNTS], int count)
{
    struct transaction t;
    int slot;
    int shown = 0;
    int serial = 1;
    char type[20];

    system("cls");
    printf("%22s\n", BANK_NAME);
    printf("========================================\n");
    printf("%29s\n", "TRANSACTION HISTORY");
    printf("========================================\n");
    slot = Login(list, count);

    if (slot == -1)
    {
        return;
    }

    FILE *fp = fopen(TRANSACTIONS_FILE, "rb");

    if (fp == NULL)
    {
        printf("\nNo transaction history found.\n");
        return;
    }

    system("cls");
    printf("%32s\n", BANK_NAME);
    printf("===============================================================\n");
    printf("%42s\n", "BANK TRANSACTION STATEMENT");
    printf("===============================================================\n");

    printf("\nACCOUNT INFORMATION\n");
    printf("---------------------------------------------------------------\n");

    printf("%-20s: %d\n", "Account ID", list[slot].id);
    printf("%-20s: %s\n", "Account Holder",
           list[slot].Account_holder_name);

    printf("%-20s: %s\n", "Account Type",
           list[slot].type == SAVINGS ? "Savings" : "Current");

    printf("%-20s: Rs %.2lf\n", "Current Balance",
           list[slot].balance);

    printf("\nTRANSACTION DETAILS\n");
    printf("---------------------------------------------------------------\n");

    printf("%-5s %-17s %-14s %-14s\n",
           "No.", "TYPE", "AMOUNT", "BALANCE");

    printf("---------------------------------------------------------------\n");

    while (fread(&t, sizeof(struct transaction), 1, fp) == 1)
    {
        if (t.accountId == list[slot].id)
        {
            switch (t.kind)
            {
            case TX_DEPOSIT:
                strcpy(type, "DEPOSIT");
                break;

            case TX_WITHDRAW:
                strcpy(type, "WITHDRAW");
                break;

            case TX_TRANSFER_OUT:
                strcpy(type, "TRANSFER OUT");
                break;

            case TX_TRANSFER_IN:
                strcpy(type, "TRANSFER IN");
                break;

            default:
                strcpy(type, "UNKNOWN");
                break;
            }

            printf("%-5d %-17s Rs %-10.2lf Rs %.2lf\n",
                   serial, type, t.amount, t.balanceAfter);

            if (t.kind == TX_TRANSFER_OUT ||
                t.kind == TX_TRANSFER_IN)
            {
                printf("      Transfer Account ID: %d\n\n", t.otherId);
            }

            serial++;
            shown++;
        }
    }

    printf("---------------------------------------------------------------\n");

    printf("Total Transactions: %d\n", shown);

    printf("Current Balance: Rs %.2lf\n", list[slot].balance);

    printf("===============================================================\n");

    printf("For help call %s\n", BANK_PHONE);
    printf("\n\t\tThank you for banking with us!\n");

    fclose(fp);
}

int main()
{
    int count, choice;
    struct account acco[MAX_ACCOUNTS];
    count = loadData(acco);
    if (count < 0)
    {
        printf("accounts.dat is damaged. Program stopped so your data is not overwritten.\n");
        exit(1);
    }
    while (1)
    {
        system("cls");
        choice = Menu();

        switch (choice)
        {
        case 1:
            count = CreateAccount(acco, count);
            break;
        case 2:
            Deposit(acco, count);
            break;
        case 3:
            Withdraw(acco, count);
            break;
        case 4:
            Transfer(acco, count);
            break;
        case 5:
            Viewaccount(acco, count);
            break;
        case 6:
            count = deleteAccount(acco, count);
            break;
        case 7:
            listAccounts(acco, count);
            break;
        case 8:
            showHistory(acco, count);
            break;
        case 9:
            printf("Thank you for banking with " BANK_NAME "!\n");
            exit(0);
            break;

        default:
            system("cls");
            printf("\n ------------------------------------------------------------------------------");
            printf("\n \n  You have entered the wrong value, please enter a number in the range 1 to 9. \n");
            printf("\n ------------------------------------------------------------------------------\n\n");
            break;
        }
        saveData(acco, count);
        printf("\nPress any key to continue...");
        _getch();
    }
}