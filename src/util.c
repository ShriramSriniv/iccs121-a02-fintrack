/*
 * util.c
 * Small helpers for reading user input safely.
 * Reading a whole line and then parsing it avoids the leftover newline
 * problems that come with scanf, and lets us reject bad input cleanly.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "util.h"

int read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;  /* End of input. */
    }

    /* Replace the trailing newline with a terminator. */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    return 1;
}

double read_positive_amount(void) {
    char buffer[64];

    while (1) {
        printf("Enter amount: ");
        if (!read_line(buffer, sizeof(buffer))) {
            return -1.0;  /* Input ended, treat as a cancel. */
        }

        /* An empty entry is not a number. */
        if (buffer[0] == '\0') {
            printf("Amount cannot be empty. Please try again.\n");
            continue;
        }

        char *end = NULL;
        double value = strtod(buffer, &end);

        /* Allow trailing spaces so "100 " is still accepted. */
        while (*end == ' ' || *end == '\t') {
            end++;
        }

        /* If anything other than spaces is left, the input was not a clean number. */
        if (*end != '\0') {
            printf("Invalid amount. Please enter a number.\n");
            continue;
        }

        /* Reject zero and negative values for both income and expenses. */
        if (value <= 0.0) {
            printf("Amount must be a positive number.\n");
            continue;
        }

        return value;
    }
}
