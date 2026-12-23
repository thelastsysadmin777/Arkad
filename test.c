#include "tracker.h"

#include <assert.h>
#include <stdio.h>


/*
 * FUNCTION: main
 *
 * Purpose:
 * Tests monetary amount validation
 * and date validation.
 */

int main(void)
{
    /*
     * Valid monetary amounts.
     */

    const char *good[] = {

        "0.01",

        "1",

        "2.5",

        "9999999999.99",

        NULL
    };


    /*
     * Invalid monetary amounts.
     */

    const char *bad[] = {

        "",

        "0",

        "0.00",

        "-1",

        "1.234",

        "1.",

        "1e2",

        "10000000000",

        ".5",

        "1x",

        NULL
    };


    /*
     * Test accepted amounts.
     */

    for (int i = 0; good[i]; i++)
    {
        assert(valid_amount(good[i]));
    }


    /*
     * Test rejected amounts.
     */

    for (int i = 0; bad[i]; i++)
    {
        assert(!valid_amount(bad[i]));
    }


    /*
     * Test valid dates.
     */

    assert(valid_date("2000-02-29"));

    assert(valid_date("2026-12-31"));


    /*
     * Test invalid dates.
     */

    assert(!valid_date("1900-02-29"));

    assert(!valid_date("2025-04-31"));

    assert(!valid_date("2026-13-01"));

    assert(!valid_date("2026-1-01"));

    assert(!valid_date("2026-01-00"));


    puts("Amount and date tests passed.");


    return 0;
}
