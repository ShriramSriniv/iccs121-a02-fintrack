/*
 * storage.c
 * Reading and writing the transaction log file.
 * Loading happens once at startup when the user chooses to resume.
 * Saving happens once when the user quits, which keeps the file untouched
 * if the program stops for any other reason.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

/* Remove a trailing newline or carriage return left by fgets. */
static void strip_newline(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

Transaction *storage_load(const char *path) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return NULL;  /* No file yet, the caller starts with an empty list. */
    }

    Transaction *head = NULL;
    Transaction *tail = NULL;
    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL) {
        strip_newline(line);

        /* Skip blank lines and comment lines that begin with '#'. */
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        /* Each data line looks like TYPE|DESCRIPTION|AMOUNT. */
        char *type_str = strtok(line, "|");
        char *desc_str = strtok(NULL, "|");
        char *amount_str = strtok(NULL, "|");
        if (type_str == NULL || desc_str == NULL || amount_str == NULL) {
            continue;  /* Malformed line, ignore it rather than crash. */
        }

        TxType type = (strcmp(type_str, "INC") == 0) ? INCOME : EXPENSE;
        double amount = strtod(amount_str, NULL);

        Transaction *node = tx_create(type, desc_str, amount, TX_SAVED);
        if (node == NULL) {
            continue;
        }

        /* Append so the list keeps the same order as the file. */
        if (head == NULL) {
            head = node;
            tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }

    fclose(fp);
    return head;
}

int storage_save(const char *path, const Transaction *head) {
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return 0;
    }

    /* Write the same header the loader knows how to skip. */
    fprintf(fp, "# Format: TYPE|DESCRIPTION|AMOUNT\n");
    fprintf(fp, "# TYPE: INC (Income) or EXP (Expense)\n");
    fprintf(fp, "# AMOUNT: Positive decimal number\n");
    fprintf(fp, "\n");

    for (const Transaction *current = head; current != NULL; current = current->next) {
        if (current->status == TX_DELETED) {
            continue;  /* Deleted entries are not written back. */
        }
        const char *type_str = (current->type == INCOME) ? "INC" : "EXP";
        fprintf(fp, "%s|%s|%.2f\n", type_str, current->description, current->amount);
    }

    fclose(fp);
    return 1;
}
