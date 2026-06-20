/*
 * transaction.c
 * Linked list operations for the Personal Finance Tracker.
 * Every transaction is held in a singly linked list so that nodes can be
 * inserted at any position and marked for deletion without moving memory
 * around or resizing an array.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transaction.h"

Transaction *tx_create(TxType type, const char *description, double amount, TxStatus status) {
    Transaction *node = (Transaction *)malloc(sizeof(Transaction));
    if (node == NULL) {
        return NULL;
    }

    node->type = type;
    /* Copy the label safely and always terminate it. */
    strncpy(node->description, description, MAX_DESC - 1);
    node->description[MAX_DESC - 1] = '\0';
    node->amount = amount;
    node->status = status;
    node->next = NULL;
    return node;
}

void tx_insert(Transaction **head, Transaction *node, int position) {
    if (node == NULL) {
        return;
    }

    /* Empty list, or insertion at the very front. */
    if (*head == NULL || position == 1) {
        node->next = *head;
        *head = node;
        return;
    }

    /*
     * Walk the list until current sits on the node that should come
     * right before the new one. When position is 0 or larger than the
     * list, the loop runs to the tail and the node is appended.
     */
    Transaction *current = *head;
    int index = 1;
    while (current->next != NULL && (position <= 0 || index < position - 1)) {
        current = current->next;
        index++;
    }

    node->next = current->next;
    current->next = node;
}

int tx_mark_deleted(Transaction *head, int position) {
    if (position < 1) {
        return 0;
    }

    Transaction *current = head;
    int index = 1;
    while (current != NULL && index < position) {
        current = current->next;
        index++;
    }

    if (current == NULL) {
        return 0;  /* Position was past the end of the list. */
    }

    current->status = TX_DELETED;
    return 1;
}

double tx_balance(const Transaction *head) {
    double total = 0.0;
    for (const Transaction *current = head; current != NULL; current = current->next) {
        /* A node marked for deletion no longer counts toward the balance. */
        if (current->status != TX_DELETED) {
            total += current->amount;
        }
    }
    return total;
}

int tx_count(const Transaction *head) {
    int count = 0;
    for (const Transaction *current = head; current != NULL; current = current->next) {
        count++;
    }
    return count;
}

void tx_free(Transaction *head) {
    while (head != NULL) {
        Transaction *next = head->next;
        free(head);
        head = next;
    }
}
