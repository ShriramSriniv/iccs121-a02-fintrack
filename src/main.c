/*
 * main.c
 * Entry point for the Personal Finance Tracker.
 * Holds the command loop, prints the running balance, and ties together
 * the linked list, the file storage, and the input helpers.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transaction.h"
#include "storage.h"
#include "util.h"

/* Path to the transaction log, read at startup and written on quit. */
#define LOG_PATH "logs/transaction_log.txt"

/* Print the current balance followed by the matching budget message. */
static void print_status(const Transaction *head) {
    double balance = tx_balance(head);

    printf("\nCurrent Balance: ");
    if (balance < 0) {
        /* Show negatives as -$amount to match the expected format. */
        printf("-$%.2f\n", -balance);
    } else {
        printf("$%.2f\n", balance);
    }

    printf("Budget Status: %s\n\n", (balance < 0) ? "Over Budget!" : "Within Budget");
}

/* Print every transaction with a marker for its current state. */
static void print_transactions(const Transaction *head) {
    printf("[ Transactions ]\n");

    int index = 1;
    for (const Transaction *current = head; current != NULL; current = current->next) {
        const char *marker;
        switch (current->status) {
            case TX_SAVED:   marker = "(saved)"; break;
            case TX_NEW:     marker = "+++ i";   break;
            case TX_DELETED: marker = "--- d";   break;
            default:         marker = "";        break;
        }

        /* Fixed widths keep the description, amount, and marker columns aligned. */
        printf("%2d. %-20s %+10.2f   %s\n", index, current->description, current->amount, marker);
        index++;
    }

    if (head == NULL) {
        printf("(no transactions yet)\n");
    }

    print_status(head);
}

/* Walk the user through adding an income or an expense. */
static void handle_add(Transaction **head, TxType type) {
    char description[MAX_DESC];
    const char *label = (type == INCOME) ? "income" : "expense";

    printf("Enter %s description: ", label);
    if (!read_line(description, sizeof(description)) || description[0] == '\0') {
        printf("Description cannot be empty. Transaction cancelled.\n\n");
        return;
    }

    double amount = read_positive_amount();
    if (amount < 0) {
        return;  /* Input ended during amount entry. */
    }

    /* Expenses are stored as negative numbers so the balance is a simple sum. */
    double signed_amount = (type == EXPENSE) ? -amount : amount;

    /* Ask where the new transaction should go. 0 means append at the end. */
    char pos_buffer[32];
    int position = 0;
    printf("Insert at position (0 to append at end): ");
    if (read_line(pos_buffer, sizeof(pos_buffer)) && pos_buffer[0] != '\0') {
        position = atoi(pos_buffer);
        if (position < 0) {
            position = 0;
        }
    }

    Transaction *node = tx_create(type, description, signed_amount, TX_NEW);
    if (node == NULL) {
        printf("Memory allocation failed. Transaction not added.\n\n");
        return;
    }

    tx_insert(head, node, position);

    if (position == 0) {
        printf("%s added.\n", (type == INCOME) ? "Income" : "Expense");
    } else {
        printf("%s added at position %d.\n", (type == INCOME) ? "Income" : "Expense", position);
    }

    print_status(*head);
}

/* Mark a transaction for deletion, checking the position first. */
static void handle_delete(Transaction *head, int position) {
    int total = tx_count(head);

    if (position < 1 || position > total) {
        printf("Invalid position. There %s %d transaction%s in the list.\n\n",
               (total == 1) ? "is" : "are", total, (total == 1) ? "" : "s");
        return;
    }

    if (tx_mark_deleted(head, position)) {
        printf("Transaction at position %d marked for deletion.\n", position);
        print_status(head);
    } else {
        printf("Could not delete the transaction at position %d.\n\n", position);
    }
}

int main(void) {
    Transaction *head = NULL;
    char input[128];

    printf("Welcome to your Personal Finance Tracker!\n\n");

    /* Offer to resume the previous session from the log file. */
    printf("Would you like to resume your previous session? (y/n): ");
    if (read_line(input, sizeof(input)) && (input[0] == 'y' || input[0] == 'Y')) {
        head = storage_load(LOG_PATH);
        if (head != NULL) {
            printf("\nResuming from last session...\n");
            printf("Previous transactions loaded.\n");
            print_status(head);
        } else {
            printf("\nNo previous transactions found. Starting fresh.\n\n");
        }
    } else {
        printf("\nStarting a new session.\n\n");
    }

    /* Main command loop. */
    while (1) {
        printf("Enter command: ");
        if (!read_line(input, sizeof(input))) {
            break;  /* Input stream ended, leave the file untouched. */
        }

        /* Skip any leading spaces before matching the command. */
        char *cmd = input;
        while (*cmd == ' ') {
            cmd++;
        }

        if (strncmp(cmd, "add income", 10) == 0) {
            handle_add(&head, INCOME);
        } else if (strncmp(cmd, "add expense", 11) == 0) {
            handle_add(&head, EXPENSE);
        } else if (strncmp(cmd, "delete", 6) == 0) {
            /* Read the position that follows the word delete. */
            char *arg = cmd + 6;
            while (*arg == ' ') {
                arg++;
            }
            if (*arg == '\0') {
                printf("Usage: delete <position>\n\n");
            } else {
                handle_delete(head, atoi(arg));
            }
        } else if (strcmp(cmd, "print") == 0) {
            print_transactions(head);
        } else if (strcmp(cmd, "quit") == 0) {
            printf("Saving transactions to file...\n");
            if (storage_save(LOG_PATH, head)) {
                printf("Done. Exiting program.\n");
            } else {
                printf("Warning: could not write to %s.\n", LOG_PATH);
            }
            break;
        } else if (cmd[0] == '\0') {
            /* Ignore an empty line and prompt again. */
        } else {
            printf("Unknown command. Try: add income, add expense, delete <position>, print, quit\n\n");
        }
    }

    tx_free(head);
    return 0;
}
