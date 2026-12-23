#ifndef TRACKER_H
#define TRACKER_H

#include <stdbool.h>
#include <stddef.h>

/*
 * STRUCT: Expense
 *
 * Purpose:
 * Represents a single expense entered by the user.
 *
 * Members:
 * date     - Date of the expense.
 * category - Classification of the expense.
 * amount   - Monetary amount stored as decimal text.
 * note     - Optional description of the expense.
 *
 * The additional character in each array allows
 * room for the null terminator.
 */

typedef struct {
   char date[11];
   char category[41];
   char amount[14];
   char note[161];
} Expense;

/*
 * Determines whether a date is valid.
 */

bool valid_date(const char *date);

/*
 * Determines whether a monetary amount is valid.
 */
bool valid_amount(const char *amount);


/*
 * Reads user input into a character array.
 */
bool prompt(
   const char *label,
   char *dest,
   size_t capacity
);


/*
 * Populates an Expense struct using user input.
 */
bool read_expense(Expense *entry);

#endif
