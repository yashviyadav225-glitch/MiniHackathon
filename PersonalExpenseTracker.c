#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 1000
#define MAX_AMOUNT 1000000

struct Expense {
    int id;
    char date[11];
    int amount;
    char type[10];
    char category[30];
};

struct FinancialProfile {
    int income;
    int budget;
    int savingsPercent;
};

struct Expense expenses[MAX_EXPENSES];
int expenseCount = 0;
int nextId = 1;
struct FinancialProfile profile;

char needCategories[7][30] = {"Groceries/Food", "Transport", "Bills", "Education",
                              "Healthcare", "Rent/Hostel", "Other"};
char wantCategories[7][30] = {"Takeout", "Shopping", "Entertainment", "Outings",
                              "Subscriptions", "Hobbies", "Other"};

/* ---------- Input ---------- */
int readNumber(char prompt[], int min, int max) {
    int number, result, next;
    while (1) {
        printf("%s", prompt);
        result = scanf("%9d", &number);
        if (result == EOF) {
            exit(0);
        }
        next = getchar();
        if (result == 1 && next == '\n' && number >= min && number <= max) {
            return number;
        }
        while (next != '\n' && next != EOF) {   /* discard the rest of the line */
            next = getchar();
        }
        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

void readDate(char date[]) {
    char text[20], extra;
    int day, month, year, ch;
    while (1) {
        printf("Enter date (DD/MM/YYYY): ");
        if (scanf("%19s", text) == EOF) {
            exit(0);
        }
        do {
            ch = getchar();
        } while (ch != '\n' && ch != EOF);
        if (sscanf(text, "%d/%d/%d%c", &day, &month, &year, &extra) == 3 &&
            day >= 1 && day <= 31 && month >= 1 && month <= 12 &&
            year >= 2000 && year <= 2100) {
            sprintf(date, "%02d/%02d/%04d", day, month, year);
            return;
        }
        printf("Invalid date. Example: 27/11/2026\n");
    }
}

void chooseType(char type[]) {
    printf("\nExpense Type:\n1. Need\n2. Want\n");
    if (readNumber("Enter choice: ", 1, 2) == 1) {
        strcpy(type, "Need");
    } else {
        strcpy(type, "Want");
    }
}

void chooseCategory(char type[], char category[]) {
    int i, choice;
    int isNeed = (strcmp(type, "Need") == 0);
    printf("\n%s Category:\n", type);
    for (i = 0; i < 7; i++) {
        printf("%d. %s\n", i + 1, isNeed ? needCategories[i] : wantCategories[i]);
    }
    choice = readNumber("Enter choice: ", 1, 7);
    strcpy(category, isNeed ? needCategories[choice - 1] : wantCategories[choice - 1]);
}

/* Used by both Add and Edit */
void enterDetails(int i) {
    readDate(expenses[i].date);
    expenses[i].amount = readNumber("Enter amount: ", 1, MAX_AMOUNT);
    chooseType(expenses[i].type);
    chooseCategory(expenses[i].type, expenses[i].category);
}

/* ---------- Files ---------- */
void saveProfile(void) {
    FILE *file = fopen("profile.txt", "w");
    if (file == NULL) {
        printf("Could not save profile.\n");
        return;
    }
    fprintf(file, "%d %d %d\n", profile.income, profile.budget, profile.savingsPercent);
    fclose(file);
}

int loadProfile(void) {
    FILE *file = fopen("profile.txt", "r");
    int result;
    if (file == NULL) {
        return 0;
    }
    result = fscanf(file, "%d %d %d", &profile.income, &profile.budget,
                    &profile.savingsPercent);
    fclose(file);
    return result == 3 && profile.budget > 0;
}

void saveExpenses(void) {
    FILE *file = fopen("expenses.txt", "w");
    int i;
    if (file == NULL) {
        printf("Could not save expenses.\n");
        return;
    }
    fprintf(file, "%d\n", nextId);
    for (i = 0; i < expenseCount; i++) {
        fprintf(file, "%d %s %d %s %s\n", expenses[i].id, expenses[i].date,
                expenses[i].amount, expenses[i].type, expenses[i].category);
    }
    fclose(file);
}

void loadExpenses(void) {
    FILE *file = fopen("expenses.txt", "r");
    if (file == NULL) {
        return;
    }
    if (fscanf(file, "%d", &nextId) == 1) {
        while (expenseCount < MAX_EXPENSES &&
               fscanf(file, "%d %10s %d %9s %29s", &expenses[expenseCount].id,
                      expenses[expenseCount].date, &expenses[expenseCount].amount,
                      expenses[expenseCount].type,
                      expenses[expenseCount].category) == 5) {
            expenseCount++;
        }
    }
    fclose(file);
}

/* ---------- Calculations and display ---------- */
int isInMonth(char date[], int month, int year) {
    int d = 0, m = 0, y = 0;
    sscanf(date, "%d/%d/%d", &d, &m, &y);
    return m == month && y == year;
}

int getMonthlyTotal(int month, int year) {
    int i, total = 0;
    for (i = 0; i < expenseCount; i++) {
        if (isInMonth(expenses[i].date, month, year)) {
            total += expenses[i].amount;
        }
    }
    return total;
}

void showBudgetAlert(int spent) {
    float percent = spent * 100.0 / profile.budget;
    printf("\nTotal Spent:      Rs. %d\n", spent);
    printf("Budget Remaining: Rs. %d\n", profile.budget - spent);
    printf("Budget Used:      %.2f%%\n", percent);
    printf("Alert: ");
    if (spent > profile.budget) {
        printf("BUDGET EXCEEDED\n");
    } else if (spent == profile.budget) {
        printf("LIMIT REACHED\n");
    } else if (percent >= 90) {
        printf("CRITICAL\n");
    } else if (percent >= 75) {
        printf("WARNING\n");
    } else if (percent >= 50) {
        printf("NOTICE\n");
    } else {
        printf("SAFE\n");
    }
}

void printHeader(void) {
    printf("\n%-4s %-12s %-8s %-7s %s\n", "ID", "Date", "Amount", "Type", "Category");
    printf("---------------------------------------------------\n");
}

void printExpense(int i) {
    printf("%-4d %-12s %-8d %-7s %s\n", expenses[i].id, expenses[i].date,
           expenses[i].amount, expenses[i].type, expenses[i].category);
}

/* ---------- Menu features ---------- */
void addExpense(void) {
    int month, year, day;
    if (expenseCount >= MAX_EXPENSES) {
        printf("Expense list is full.\n");
        return;
    }
    enterDetails(expenseCount);
    expenses[expenseCount].id = nextId;
    sscanf(expenses[expenseCount].date, "%d/%d/%d", &day, &month, &year);
    expenseCount++;
    nextId++;
    saveExpenses();
    printf("\nExpense added successfully!\nExpense ID: %d\n", nextId - 1);
    showBudgetAlert(getMonthlyTotal(month, year));
}

void viewAllExpenses(void) {
    int i;
    if (expenseCount == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }
    printHeader();
    for (i = 0; i < expenseCount; i++) {
        printExpense(i);
    }
}

void monthlySummary(void) {
    int month = readNumber("Enter month: ", 1, 12);
    int year = readNumber("Enter year: ", 2000, 2100);
    int total = getMonthlyTotal(month, year);
    int needs = 0, highest = 0;
    int t, c, i, sum;
    char type[10], name[30];
    char highestName[30] = "None", highestType[10] = "-";

    printf("\n========== MONTHLY SUMMARY ==========\n");
    printf("Income:             Rs. %d\n", profile.income);
    printf("Monthly Budget:     Rs. %d\n", profile.budget);
    printf("Total Expenses:     Rs. %d\n", total);
    printf("Remaining Budget:   Rs. %d\n", profile.budget - total);
    printf("Potential Savings:  Rs. %d\n", profile.income - total);
    if (total == 0) {
        printf("\nNo expenses for this month.\n");
        return;
    }
    for (i = 0; i < expenseCount; i++) {
        if (isInMonth(expenses[i].date, month, year) &&
            strcmp(expenses[i].type, "Need") == 0) {
            needs += expenses[i].amount;
        }
    }
    printf("\n--- NEEDS VS WANTS ---\n");
    printf("Needs: Rs. %d (%.2f%%)\n", needs, needs * 100.0 / total);
    printf("Wants: Rs. %d (%.2f%%)\n", total - needs, (total - needs) * 100.0 / total);

    printf("\n--- CATEGORY ANALYSIS ---\n");
    for (t = 0; t < 2; t++) {               /* 0 = Need, 1 = Want */
        strcpy(type, t == 0 ? "Need" : "Want");
        for (c = 0; c < 7; c++) {
            strcpy(name, t == 0 ? needCategories[c] : wantCategories[c]);
            sum = 0;
            for (i = 0; i < expenseCount; i++) {
                if (isInMonth(expenses[i].date, month, year) &&
                    strcmp(expenses[i].type, type) == 0 &&
                    strcmp(expenses[i].category, name) == 0) {
                    sum += expenses[i].amount;
                }
            }
            if (sum > 0) {
                printf("%s - %s: Rs. %d\n", type, name, sum);
            }
            if (sum > highest) {
                highest = sum;
                strcpy(highestName, name);
                strcpy(highestType, type);
            }
        }
    }
    printf("\nHighest Spending Category: %s (%s)\n", highestName, highestType);
    printf("Amount: Rs. %d\n", highest);
}

void budgetStatus(void) {
    int month = readNumber("Enter month: ", 1, 12);
    int year = readNumber("Enter year: ", 2000, 2100);
    printf("\nMonthly Budget:   Rs. %d", profile.budget);
    showBudgetAlert(getMonthlyTotal(month, year));
}

void savingsStatus(void) {
    int month = readNumber("Enter month: ", 1, 12);
    int year = readNumber("Enter year: ", 2000, 2100);
    int spent = getMonthlyTotal(month, year);
    int savings = profile.income - spent;
    float target = profile.income * profile.savingsPercent / 100.0;

    printf("\nIncome:            Rs. %d\n", profile.income);
    printf("Expenses:          Rs. %d\n", spent);
    printf("Potential Savings: Rs. %d\n", savings);
    printf("Savings Target:    Rs. %.2f\n", target);
    if (savings >= target) {
        printf("Savings goal achieved!\n");
    } else {
        printf("You are Rs. %.2f short of your savings goal.\n", target - savings);
    }
}

void searchExpense(void) {
    int choice, i, match, found = 0;
    char date[11], type[10], category[30];

    printf("\n1. Search by Date\n2. Search by Category\n3. Search by Need/Want\n");
    choice = readNumber("Enter choice: ", 1, 3);
    if (choice == 1) {
        readDate(date);
    } else {
        chooseType(type);
        if (choice == 2) {
            chooseCategory(type, category);
        }
    }
    for (i = 0; i < expenseCount; i++) {
        if (choice == 1) {
            match = strcmp(expenses[i].date, date) == 0;
        } else if (choice == 2) {
            match = strcmp(expenses[i].type, type) == 0 &&
                    strcmp(expenses[i].category, category) == 0;
        } else {
            match = strcmp(expenses[i].type, type) == 0;
        }
        if (match) {
            if (found == 0) {
                printHeader();
            }
            printExpense(i);
            found++;
        }
    }
    if (found == 0) {
        printf("No matching expenses found.\n");
    }
}

/* Returns the array position of the entered ID, or -1 */
int findExpense(void) {
    int id = readNumber("Enter Expense ID: ", 1, 999999999);
    int i;
    for (i = 0; i < expenseCount; i++) {
        if (expenses[i].id == id) {
            printHeader();
            printExpense(i);
            return i;
        }
    }
    printf("Expense not found.\n");
    return -1;
}

void editExpense(void) {
    int index = findExpense();
    if (index == -1) {
        return;
    }
    printf("\nEnter the new details.\n");
    enterDetails(index);
    saveExpenses();
    printf("Expense updated successfully.\n");
}

void deleteExpense(void) {
    int i, index = findExpense();
    if (index == -1) {
        return;
    }
    printf("\nDelete this expense?\n1. Yes\n2. No\n");
    if (readNumber("Enter choice: ", 1, 2) == 2) {
        printf("Deletion cancelled.\n");
        return;
    }
    for (i = index; i < expenseCount - 1; i++) {
        expenses[i] = expenses[i + 1];
    }
    expenseCount--;
    saveExpenses();
    printf("Expense deleted successfully.\n");
}

void setupProfile(void) {
    profile.income = readNumber("Monthly income/allowance: ", 0, MAX_AMOUNT);
    profile.budget = readNumber("Monthly budget: ", 1, MAX_AMOUNT);
    profile.savingsPercent = readNumber("Savings goal percentage: ", 0, 100);
    saveProfile();
}

void settings(void) {
    int choice;
    printf("\n1. Change Monthly Income\n2. Change Monthly Budget\n");
    printf("3. Change Savings Goal Percentage\n4. Back\n");
    choice = readNumber("Enter choice: ", 1, 4);
    if (choice == 4) {
        return;
    }
    if (choice == 1) {
        profile.income = readNumber("New income: ", 0, MAX_AMOUNT);
    } else if (choice == 2) {
        profile.budget = readNumber("New budget: ", 1, MAX_AMOUNT);
    } else {
        profile.savingsPercent = readNumber("New savings percentage: ", 0, 100);
    }
    saveProfile();
    printf("Settings updated.\n");
}

int main(void) {
    int choice;
    if (loadProfile() == 0) {
        printf("Welcome! Set up your financial profile.\n");
        setupProfile();
    }
    loadExpenses();

    do {
        printf("\n====================================\n");
        printf("      PERSONAL EXPENSE TRACKER\n");
        printf("====================================\n");
        printf("1. Add Expense\n2. View All Expenses\n3. Monthly Summary\n");
        printf("4. Budget Status\n5. Savings Status\n6. Search Expense\n");
        printf("7. Edit Expense\n8. Delete Expense\n9. Settings\n10. Exit\n");
        printf("------------------------------------\n");
        choice = readNumber("Enter your choice: ", 1, 10);

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewAllExpenses(); break;
            case 3: monthlySummary(); break;
            case 4: budgetStatus(); break;
            case 5: savingsStatus(); break;
            case 6: searchExpense(); break;
            case 7: editExpense(); break;
            case 8: deleteExpense(); break;
            case 9: settings(); break;
            case 10:
                saveProfile();
                saveExpenses();
                printf("Data saved successfully.\nGoodbye!\n");
                break;
        }
    } while (choice != 10);

    return 0;
}
