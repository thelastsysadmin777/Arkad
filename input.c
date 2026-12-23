#include "tracker.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/*
 * FUNCTION: valid_date
 *
 * Purpose:
 * Determines whether a date is valid.
 *
 * Parameters:
 * s - Pointer to a date string.
 *
 * Returns:
 * true  - Valid date.
 * false - Invalid date.
 *
 * Expected format:
 * YYYY-MM-DD
 */

bool valid_date(const char *s)
{
    /*
     * Verify the length and position
     * of the hyphens.
     */

    if (strlen(s) != 10 ||
        s[4] != '-' ||
        s[7] != '-')
    {
        return false;
    }


    /*
     * Verify that all remaining
     * characters are digits.
     */

    for (int i = 0; i < 10; i++)
    {
        if (i != 4 &&
            i != 7 &&
            (s[i] < '0' || s[i] > '9'))
        {
            return false;
        }
    }


    /*
     * Extract the year, month, and day.
     */

    int y = atoi(s); // covers 0-3 (1-4) 

    int m = atoi(s + 5); // skips the first hyphen (goes to the 6th integer and continues until the 8th)

    int d = atoi(s + 8); // skips the second hyphen (goes to the 9th integer and continues from there)


    /*
     * Number of days in each month.
     *
     * Index zero is unused so that
     * January corresponds to index one.
     */

    int days[] = {
        0,
        31,
        28,
        31,
        30,
        31,
        30,
        31,
        31,
        30,
        31,
        30,
        31
    };


    /*
     * Determine whether the year
     * is a leap year.
     */

    if (y % 4 == 0 &&
        (y % 100 != 0 || y % 400 == 0))
    {
        days[2]++;
    }


    /*
     * Return the result of all
     * remaining validation checks.
     */

    return y >= 1000 &&
           m >= 1 &&
           m <= 12 &&
           d >= 1 &&
           d <= days[m];
}


/*
 * FUNCTION: valid_amount
 *
 * Purpose:
 * Validates a positive monetary amount.
 *
 * Parameters:
 * s - Pointer to an amount string.
 *
 * Returns:
 * true  - Valid monetary amount.
 * false - Invalid monetary amount.
 */

bool valid_amount(const char *s)
{
    /*
     * Count digits before the decimal point.
     */

    size_t whole = strspn(
        s,
        "0123456789"
    );


    /*
     * Reject empty values, excessively
     * large values, and zero amounts.
     */

    if (!whole ||
        whole > 10 ||
        !strpbrk(s, "123456789"))
    {
        return false;
    }


    /*
     * Move the pointer past the
     * whole-number portion.
     */

    const char *rest = s + whole;


    /*
     * An integer such as 25 is valid.
     */

    if (!*rest)
    {
        return true;
    }


    /*
     * The next character must be
     * a decimal point.
     */

    if (*rest++ != '.')
    {
        return false;
    }


    /*
     * Count digits after the decimal point.
     */

    size_t fraction = strspn(
        rest,
        "0123456789"
    );


    /*
     * Allow one or two decimal places.
     */

    return fraction >= 1 &&
           fraction <= 2 &&
           rest[fraction] == 0;
}


/*
 * FUNCTION: prompt
 *
 * Purpose:
 * Reads a line of text from the user.
 *
 * Parameters:
 * label    - Message displayed to the user.
 * dest     - Destination character array.
 * capacity - Maximum destination size.
 *
 * Returns:
 * true  - Input successfully collected.
 * false - Input failed or exceeded capacity.
 */

bool prompt(
    const char *label,
    char *dest,
    size_t capacity
)
{
    /*
     * Temporary input buffer.
     */

    char line[512];


    /*
     * Display the prompt.
     */

    printf("%s", label);

    fflush(stdout);


    /*
     * Read user input.
     */

    if (!fgets(line, sizeof line, stdin))
    {
        return false;
    }


    /*
     * Detect oversized input and remove
     * remaining characters from stdin.
     */

    if (!strchr(line, '\n') && !feof(stdin))
    {
        int c;

        while ((c = getchar()) != EOF &&
               c != '\n')
        {
        }

        puts("Line too long.");

        return false;
    }


    /*
     * Skip leading spaces and tabs.
     */

    char *start = line + strspn(
        line,
        " \t"
    );


    /*
     * Determine the length of the
     * input before the newline.
     */

    size_t n = strcspn(
        start,
        "\r\n"
    );


    /*
     * Remove trailing spaces and tabs.
     */

    while (n &&
           (start[n - 1] == ' ' ||
            start[n - 1] == '\t'))
    {
        n--;
    }


    /*
     * Prevent writing beyond the
     * destination array.
     */

    if (n >= capacity)
    {
        printf(
            "Limit is %zu bytes.\n",
            capacity - 1
        );

        return false;
    }


    /*
     * Reject embedded control characters.
     */

    for (size_t i = 0; i < n; i++)
    {
        if ((unsigned char)start[i] < 32)
        {
            return false;
        }
    }


    /*
     * Copy the validated input into
     * the destination array.
     */

    memcpy(dest, start, n);


    /*
     * Add the null terminator.
     */

    dest[n] = '\0';

    return true;
}


/*
 * FUNCTION: read_expense
 *
 * Purpose:
 * Collects expense information and stores
 * it inside an Expense struct.
 *
 * Parameters:
 * e - Pointer to an Expense struct.
 *
 * Returns:
 * true  - Expense successfully populated.
 * false - Invalid or incomplete expense.
 */

bool read_expense(Expense *e)
{
    /*
     * Collect and validate the date.
     */

    if (!prompt(
            "Date (YYYY-MM-DD): ",
            e->date,
            sizeof e->date
        ) ||
        !valid_date(e->date))
    {
        return false;
    }


    /*
     * Collect the expense category.
     */

    if (!prompt(
            "Category: ",
            e->category,
            sizeof e->category
        ) ||
        !*e->category)
    {
        return false;
    }


    /*
     * Collect and validate the amount.
     */

    if (!prompt(
            "USD (e.g. 12.50): ",
            e->amount,
            sizeof e->amount
        ) ||
        !valid_amount(e->amount))
    {
        return false;
    }


    /*
     * Collect an optional note.
     */

    return prompt(
        "Note (optional): ",
        e->note,
        sizeof e->note
    );
}
