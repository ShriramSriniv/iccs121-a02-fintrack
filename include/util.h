#ifndef UTIL_H
#define UTIL_H

/*
 * Read a full line from stdin into buffer and strip the trailing newline.
 * Returns 1 on success, 0 when the input stream ends.
 */
int read_line(char *buffer, int size);

/*
 * Prompt for and read a strictly positive amount.
 * The function keeps asking until the user enters a clean positive number,
 * rejecting empty input, text, and zero or negative values.
 * Returns the value, or a negative number if the input stream ends.
 */
double read_positive_amount(void);

#endif /* UTIL_H */
