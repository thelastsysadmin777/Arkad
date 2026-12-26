#include "tracker.h"

#include <mysql.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


/*
 * FUNCTION: Banner
 *
 * Purpose: displays the programs banner
 */



/*
 * FUNCTION: execute
 *
 * Purpose:
 * Creates and executes a prepared SQL statement.
 *
 * Parameters:
 * db     - Pointer to the MySQL connection.
 * sql    - SQL statement containing placeholders.
 * values - Array of pointers to parameter strings.
 *
 * Returns:
 * A pointer to an executed MYSQL_STMT.
 * NULL if execution fails.
 *
 * The caller must close the returned statement.
 */

static MYSQL_STMT *execute(
    MYSQL *db,
    const char *sql,
    char **values
)
{
    /*
     * Initialize a prepared statement.
     */

    MYSQL_STMT *stmt = mysql_stmt_init(db);


    /*
     * Create an array of five MYSQL_BIND structs.
     *
     * Each struct describes a parameter.
     *
     * Initialize every member to zero.
     */

    MYSQL_BIND params[5] = {0};


    /*
     * Verify statement initialization.
     */

    if (!stmt)
    {
        fprintf(
            stderr,
            "%s\n",
            mysql_error(db)
        );

        return NULL;
    }


    /*
     * Prepare the SQL statement.
     */

    if (mysql_stmt_prepare(
            stmt,
            sql,
            strlen(sql)
        ))
    {
        goto error;
    }


    /*
     * Count the number of SQL placeholders.
     */

    unsigned long count =
        mysql_stmt_param_count(stmt);


    /*
     * Ensure the parameter count is supported.
     */

    if (count > 5 ||
        (count && !values))
    {
        goto error;
    }


    /*
     * Populate each MYSQL_BIND struct.
     */

    for (unsigned long i = 0; i < count; i++)
    {
        /*
         * Tell MySQL that the parameter
         * is being supplied as a string.
         */

        params[i].buffer_type =
            MYSQL_TYPE_STRING;


        /*
         * Store the address of the string.
         */

        params[i].buffer = values[i];


        /*
         * Store the length of the string.
         */

        params[i].buffer_length =
            strlen(values[i]);
    }


    /*
     * Bind parameters to the statement.
     */

    if (count &&
        mysql_stmt_bind_param(stmt, params))
    {
        goto error;
    }


    /*
     * Execute the prepared statement.
     */

    if (mysql_stmt_execute(stmt))
    {
        goto error;
    }


    /*
     * Return the executed statement.
     */

    return stmt;


/*
 * Centralized error handling.
 */

error:

    fprintf(
        stderr,
        "Query failed: %s\n",
        mysql_stmt_error(stmt)
    );

    mysql_stmt_close(stmt);

    return NULL;
}


/*
 * FUNCTION: report
 *
 * Purpose:
 * Retrieves and displays query results.
 *
 * Parameters:
 * db     - MySQL database connection.
 * sql    - SELECT statement.
 * values - Input parameters.
 *
 * Returns:
 * true  - At least one row was retrieved
 *         and the report completed.
 * false - No rows found or query failed.
 */

static bool report(
    MYSQL *db,
    const char *sql,
    char **values
)
{
    /*
     * Execute the SELECT statement.
     */

    MYSQL_STMT *stmt = execute(
        db,
        sql,
        values
    );

    if (!stmt)
    {
        return false;
    }


    /*
     * Buffer used to store a result row.
     */

    char line[1024];


    /*
     * Actual length of the result.
     */

    unsigned long length = 0;


    /*
     * Initialize a result binding struct.
     */

    MYSQL_BIND out = {0};


    /*
     * Configure the output binding.
     */

    out.buffer_type = MYSQL_TYPE_STRING;

    out.buffer = line;

    out.buffer_length = sizeof line;

    out.length = &length;


    /*
     * Bind the result column to our buffer.
     */

    int status = mysql_stmt_bind_result(
        stmt,
        &out
    );


    /*
     * Track whether any records were found.
     */

    bool found = false;


    /*
     * Retrieve results one row at a time.
     */

    if (status == 0)
    {
        while (
            (status = mysql_stmt_fetch(stmt)) == 0
        )
        {
            printf(
                "%.*s\n",
                (int)length,
                line
            );

            found = true;
        }
    }


    /*
     * Check whether retrieval completed.
     */

    if (status != MYSQL_NO_DATA)
    {
        fprintf(
            stderr,
            "Report failed: %s\n",
            mysql_stmt_error(stmt)
        );
    }
    else if (!found)
    {
        puts("No expenses found.");
    }


    /*
     * Release statement resources.
     */

    mysql_stmt_close(stmt);


    return found &&
           status == MYSQL_NO_DATA;
}


/*
 * FUNCTION: list
 *
 * Purpose:
 * Displays every expense or retrieves
 * a single expense by ID.
 *
 * Parameters:
 * db - Database connection.
 * id - Expense ID or NULL for all entries.
 *
 * Returns:
 * Result of the report function.
 */

static bool list(
    MYSQL *db,
    char *id
)
{
    /*
     * SQL query buffer.
     */

    char sql[300];


    /*
     * Construct the SQL statement.
     *
     * If an ID is supplied, include
     * a WHERE clause.
     */

    snprintf(
        sql,
        sizeof sql,

        "SELECT CONCAT("
        "'#',id,"
        "' | ',spent_on,"
        "' | $',amount,"
        "' | ',category,"
        "' | ',note"
        ") "

        "FROM expenses %s "

        "ORDER BY spent_on DESC,id DESC",

        id ? "WHERE id=?" : ""
    );


    /*
     * Execute and display the report.
     */

    return report(
        db,
        sql,
        id ? &id : NULL
    );
}


/*
 * FUNCTION: monthly
 *
 * Purpose:
 * Calculates monthly spending grouped
 * by expense category.
 *
 * Parameters:
 * db - Database connection.
 *
 * Returns:
 * Nothing.
 */

static void monthly(MYSQL *db)
{
    /*
     * Store the requested month.
     */

    char month[8];


    /*
     * Store the first day of the month.
     */

    char date[11];


    /*
     * Collect the requested month.
     */

    if (!prompt(
            "Month (YYYY-MM): ",
            month,
            sizeof month
        ))
    {
        return;
    }


    /*
     * Convert YYYY-MM into YYYY-MM-01.
     */

    snprintf(
        date,
        sizeof date,
        "%s-01",
        month
    );


    /*
     * Validate the resulting date.
     */

    if (!valid_date(date))
    {
        puts("Invalid month.");

        return;
    }


    /*
     * Both SQL placeholders use
     * the same starting date.
     */

    char *values[] = {
        date,
        date
    };


    /*
     * Calculate spending by category.
     *
     * LAST_DAY finds the final day
     * of the requested month.
     *
     * WITH ROLLUP calculates the total.
     */

    report(
        db,

        "SELECT CONCAT("
        "IFNULL(category,'[Monthly total]'),"
        "' | $',SUM(amount)"
        ") "

        "FROM expenses "

        "WHERE spent_on BETWEEN ? "
        "AND LAST_DAY(?) "

        "GROUP BY category WITH ROLLUP",

        values
    );
}


/*
 * FUNCTION: change
 *
 * Purpose:
 * Handles adding, updating,
 * and deleting expenses.
 *
 * Parameters:
 * db     - Database connection.
 * action - Menu selection.
 *
 * Actions:
 * '1' - Add expense.
 * '4' - Update expense.
 * '5' - Delete expense.
 */

static void change(
    MYSQL *db,
    char action
)
{
    /*
     * Store the expense ID.
     */

    char id[11] = "";


    /*
     * Updating and deleting require
     * an existing expense ID.
     */

    if (action != '1')
    {
        if (!prompt(
                "Expense ID: ",
                id,
                sizeof id
            ) ||

            !*id ||

            strspn(id, "0123456789")
                != strlen(id) ||

            !list(db, id))
        {
            return;
        }
    }


    /*
     * Pointer to a prepared statement.
     */

    MYSQL_STMT *stmt;


    /*
     * DELETE EXPENSE
     */

    if (action == '5')
    {
        char answer[8];


        /*
         * Require confirmation before deletion.
         */

        if (!prompt(
                "Type DELETE to confirm: ",
                answer,
                sizeof answer
            ) ||
            strcmp(answer, "DELETE"))
        {
            puts("Cancelled.");

            return;
        }


        /*
         * Array containing the expense ID.
         */

        char *key[] = {
            id
        };


        /*
         * Execute the DELETE statement.
         */

        stmt = execute(
            db,
            "DELETE FROM expenses WHERE id=?",
            key
        );
    }


    /*
     * ADD OR UPDATE EXPENSE
     */

    else
    {
        /*
         * Create an Expense struct.
         */

        Expense e;


        /*
         * Pass the address of the struct
         * to the input function.
         */

        if (!read_expense(&e))
        {
            puts(
                "Invalid or incomplete entry. "
                "Nothing saved."
            );

            return;
        }


        /*
         * Create an array of pointers
         * to the expense data.
         *
         * The order corresponds to the
         * SQL placeholders.
         */

        char *fields[] = {

            e.date,

            e.category,

            e.amount,

            e.note,

            id
        };


        /*
         * Select INSERT or UPDATE based
         * on the user's menu selection.
         */

        stmt = execute(

            db,

            action == '1' ?

            "INSERT INTO expenses"
            "(spent_on,category,amount,note) "
            "VALUES(?,?,?,?)"

            :

            "UPDATE expenses SET "
            "spent_on=?,"
            "category=?,"
            "amount=?,"
            "note=? "
            "WHERE id=?",

            fields
        );
    }


    /*
     * Check for failed execution.
     */

    if (!stmt)
    {
        return;
    }


    /*
     * Display the newly generated ID
     * after inserting a record.
     */

    if (action == '1')
    {
        printf(
            "Saved #%llu\n",
            (unsigned long long)
            mysql_stmt_insert_id(stmt)
        );
    }


    /*
     * Check whether an existing
     * record was modified.
     */

    else if (!mysql_stmt_affected_rows(stmt))
    {
        puts("No changes.");
    }


    /*
     * Display an appropriate success message.
     */

    else
    {
        puts(
            action == '5'
            ? "Deleted."
            : "Updated."
        );
    }


    /*
     * Release the prepared statement.
     */

    mysql_stmt_close(stmt);
}


/*
 * FUNCTION: main
 *
 * Purpose:
 * Initializes MySQL, establishes a connection,
 * displays the main menu, and processes
 * user selections.
 *
 * Returns:
 * EXIT_SUCCESS - Normal termination.
 * EXIT_FAILURE - Initialization failure.
 */

int main(void)
{
    /*
     * Initialize a MySQL connection struct.
     */

    MYSQL *db = mysql_init(NULL);


    /*
     * Verify initialization.
     */

    if (!db)
    {
        return EXIT_FAILURE;
    }


    /*
     * Load database configuration,
     * connect to MySQL, and configure UTF-8.
     */

    if (
        mysql_options(
            db,
            MYSQL_READ_DEFAULT_GROUP,
            "expense_tracker"
        ) ||

        !mysql_real_connect(
            db,
            NULL,
            NULL,
            NULL,
            "expense_tracker",
            0,
            NULL,
            0
        ) ||

        mysql_set_character_set(
            db,
            "utf8mb4"
        )
    )
    {
        fprintf(
            stderr,

            "Connection failed: %s\n"
            "Check ~/.my.cnf and schema.sql.\n",

            mysql_error(db)
        );

        mysql_close(db);

        return EXIT_FAILURE;
    }


    /*
     * Store the user's menu selection.
     */

    char choice[2];


    /*
     * Main application loop.
     */

    while (!feof(stdin) && !ferror(stdin))
    {
        puts(
            "\nEXPENSES  /  USD\n"

            "1 Add   "
            "2 List   "
            "3 Monthly report   "
            "4 Edit   "
            "5 Delete   "
            "0 Quit"
        );


        /*
         * Collect the menu selection.
         */

        if (!prompt(
                "> ",
                choice,
                sizeof choice
            ))
        {
            continue;
        }


        /*
         * Exit when the user selects zero.
         */

        if (*choice == '0')
        {
            break;
        }


        /*
         * Process the menu selection.
         */

        switch (*choice)
        {
            case '1':

            case '4':

            case '5':

                change(db, *choice);

                break;


            case '2':

                list(db, NULL);

                break;


            case '3':

                monthly(db);

                break;


            default:

                puts("Choose 0 through 5.");
        }
    }


    /*
     * Close the database connection
     * before terminating the program.
     */

    mysql_close(db);


    return EXIT_SUCCESS;
}
