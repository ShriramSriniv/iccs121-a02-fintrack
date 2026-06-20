#ifndef TRANSACTION_H
#define TRANSACTION_H

/* Maximum length of a transaction description, including the null byte. */
#define MAX_DESC 100

/* Whether a transaction brings money in or takes money out. */
typedef enum {
    INCOME,
    EXPENSE
} TxType;

/*
 * Lifecycle state of a transaction during a running session.
 * The state controls how the node is shown by print and whether
 * it is written out when the user quits.
 */
typedef enum {
    TX_SAVED,    /* Loaded from the log file and not changed since. */
    TX_NEW,      /* Added this session, not written to the file yet. */
    TX_DELETED   /* Marked for removal, dropped when the file is saved. */
} TxStatus;

/* One node of the transaction linked list. */
typedef struct Transaction {
    TxType type;                  /* Income or expense. */
    char description[MAX_DESC];   /* Short human readable label. */
    double amount;                /* Signed value: income positive, expense negative. */
    TxStatus status;              /* Current lifecycle state. */
    struct Transaction *next;     /* Link to the next node, or NULL at the tail. */
} Transaction;

/*
 * Allocate a transaction node on the heap and fill in its fields.
 * Returns a pointer to the new node, or NULL if allocation fails.
 */
Transaction *tx_create(TxType type, const char *description, double amount, TxStatus status);

/*
 * Insert node into the list at a one based position.
 * A position of 0, or any value larger than the list length, appends
 * the node to the end of the list.
 */
void tx_insert(Transaction **head, Transaction *node, int position);

/*
 * Mark the node at the given one based position for deletion.
 * Returns 1 when a node was marked, 0 when the position is out of range.
 */
int tx_mark_deleted(Transaction *head, int position);

/* Total of every transaction that is not marked for deletion. */
double tx_balance(const Transaction *head);

/* Number of nodes in the list, counting nodes marked for deletion too. */
int tx_count(const Transaction *head);

/* Free every node in the list. */
void tx_free(Transaction *head);

#endif /* TRANSACTION_H */
