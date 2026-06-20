#ifndef STORAGE_H
#define STORAGE_H

#include "transaction.h"

/*
 * Read transactions from the file at path and build a linked list.
 * Comment lines starting with '#' and blank lines are ignored.
 * Returns the head of the new list, or NULL when the file is missing
 * or holds no transactions.
 */
Transaction *storage_load(const char *path);

/*
 * Write every transaction that is not marked for deletion to path,
 * overwriting whatever was there before. The original column format
 * is preserved so the file can be loaded again later.
 * Returns 1 on success, 0 when the file could not be opened for writing.
 */
int storage_save(const char *path, const Transaction *head);

#endif /* STORAGE_H */
