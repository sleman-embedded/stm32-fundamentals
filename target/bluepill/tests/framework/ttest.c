#include "ttest.h"

volatile ttest_results_t ttest_results;     /* the probe reads it, the CPU never does */

static const char *current_test;
static bool current_failed;

void ttest_begin(void)
{
    ttest_results.total = 0;
    ttest_results.failed = 0;
    ttest_results.state = TTEST_STATE_RUNNING;
    ttest_results.magic = TTEST_MAGIC;
}

void ttest_end(void)
{
    ttest_results.state = TTEST_STATE_DONE;

    while(1)
    {
        /* wait for the probe to read the results */
    }
}

void ttest_run(void (*test)(void), const char *name)
{
    current_test = name;
    current_failed = false;
    ttest_results.running = name;           /* the runner shows it on a timeout */

    test();                                 /* call through the pointer */
    ttest_results.total++;

    if(current_failed)
    {
        ttest_results.failed++;
    }
}

bool ttest_check(uint32_t expected, uint32_t actual, const char *file, uint32_t line)
{
    if(expected == actual)
    {
        return true;
    }

    if(ttest_results.failed == 0)               /* keep the first failure only */
    {
        ttest_results.fail_test = current_test;
        ttest_results.fail_file = file;
        ttest_results.fail_line = line;
        ttest_results.fail_expected = expected;
        ttest_results.fail_actual = actual;
    }

    current_failed = true;
    return false;
}
