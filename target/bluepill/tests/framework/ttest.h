#ifndef TTEST_H
#define TTEST_H

#include <stdint.h>
#include <stdbool.h>

#define TTEST_MAGIC     0x7E57C0DEU         /* "test code": the struct is valid */

typedef enum
{
    TTEST_STATE_RUNNING = 1,
    TTEST_STATE_DONE = 2
} ttest_state_e;

/* the results, in RAM, read by the probe */
typedef struct
{
    uint32_t    magic;
    uint32_t    state;
    uint32_t    total;
    uint32_t    failed;
    const char *fail_test;                  /* first failure only */
    const char *fail_file;
    uint32_t    fail_line;
    uint32_t    fail_expected;
    uint32_t    fail_actual;
    const char *running;                    /* the test running now */
} ttest_results_t;

void ttest_begin(void);
void ttest_end(void);
void ttest_run(void (*test)(void), const char *name);
bool ttest_check(uint32_t expected, uint32_t actual, const char *file, uint32_t line);

/* #test: the name of the function, as a string */
#define RUN_TEST(test)  ttest_run(test, #test)

/* on failure, record where and leave the test */
#define TEST_ASSERT_EQ(expected, actual) \
    do { if(!ttest_check((expected), (actual), __FILE__, __LINE__)) { return; } } while(0)

/* for measured values: on failure, "expected" is the limit */
#define TEST_ASSERT_AT_LEAST(min, actual) \
    do { if((actual) < (min)) { TEST_ASSERT_EQ((min), (actual)); } } while(0)

#define TEST_ASSERT_AT_MOST(max, actual) \
    do { if((actual) > (max)) { TEST_ASSERT_EQ((max), (actual)); } } while(0)

#endif
