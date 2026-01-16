#include <stdio.h>
#include <time.h>

int main() {
    float budget, expense, totalSpent = 0;
    int count = 1;
    char choice;

    
    FILE *file = fopen("expenditure_report.txt", "a");

    if (file == NULL) {
        printf("Error: Could not open the report file.\n");
        return 1;
    }

    time_t now = time(NULL);
    char *timestamp = ctime(&now);

    
    fprintf(file, "\n\n===== New Expense Session =====\n");
    fprintf(file, "Date & Time: %s", timestamp);
    fprintf(file, "-------------------------------\n");

    printf("========= Expenditure Warning System =========\n");
    printf("Enter your total budget: Rs. ");
    scanf("%f", &budget);
    fprintf(file, "Total Budget: Rs. %.2f\n\n", budget);

    do {
        printf("\nEnter expense #%d amount: Rs. ", count);
        scanf("%f", &expense);

        if (expense < 0) {
            printf("Invalid input! Expense must be a positive value.\n");
            continue;
        }

        totalSpent += expense;
        float remaining = budget - totalSpent;
        float percentUsed = (totalSpent / budget) * 100;

        printf("Total Spent: Rs. %.2f\n", totalSpent);
        printf("Remaining Budget: Rs. %.2f\n", remaining);

        fprintf(file, "Expense #%d: Rs. %.2f\n", count, expense);
        fprintf(file, "  -> Total Spent: Rs. %.2f, Remaining: Rs. %.2f (%.2f%% used)\n", totalSpent, remaining, percentUsed);

        if (percentUsed > 80 && totalSpent <= budget) {
            printf("!!!  Warning: You have used %.2f%% of your budget!\n", percentUsed);
            fprintf(file, "  !!!  Warning: Budget usage is %.2f%%\n", percentUsed);
        }

        if (totalSpent > budget) {
            float over = totalSpent - budget;
            printf("!!## Alert: You have exceeded your budget by Rs. %.2f!\n", over);
            printf("Percentage Used: %.2f%%\n", percentUsed);
            fprintf(file, "  !!## Alert: Budget exceeded by Rs. %.2f (%.2f%% used)\n", over, percentUsed);
        }

        count++;

        printf("\nDo you want to enter another expense? (Y/N): ");
        scanf(" %c", &choice);

    } while (choice == 'Y' || choice == 'y');

    float finalPercent = (totalSpent / budget) * 100;
    printf("\n=========== Summary ===========\n");
    printf("Total Budget     : Rs. %.2f\n", budget);
    printf("Total Spent      : Rs. %.2f\n", totalSpent);
    printf("Remaining Budget : Rs. %.2f\n", budget - totalSpent);
    printf("Percentage Used  : %.2f%%\n", finalPercent);

    fprintf(file, "\n=========== Final Summary ===========\n");
    fprintf(file, "Total Spent      : Rs. %.2f\n", totalSpent);
    fprintf(file, "Remaining Budget : Rs. %.2f\n", budget - totalSpent);
    fprintf(file, "Percentage Used  : %.2f%%\n", finalPercent);

    if (totalSpent > budget) {
        printf("Status           : *^* Over Budget\n");
        fprintf(file, "Status           : *^* Over Budget\n");
    } else if (finalPercent > 80) {
        printf("Status           : !!!  Nearing Budget Limit\n");
        fprintf(file, "Status           : !!!  Nearing Budget Limit\n");
    } else {
        printf("Status           : # Within Budget\n");
        fprintf(file, "Status           : # Within Budget\n");
    }

    printf("================================\n");

    fclose(file);
    printf("\n#> Report appended to 'expenditure_report.txt'\n");

    return 0;
}
