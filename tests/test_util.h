#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include <stdio.h>
#include <string.h>

static int tests_run = 0;
static int tests_failed = 0;

#define ASSERT_EQ_INT(expected, actual)                                      \
    do {                                                                     \
        int _e = (expected), _a = (actual);                                  \
        tests_run++;                                                         \
        if (_e != _a) {                                                      \
            tests_failed++;                                                  \
            printf("FAIL %s:%d: expected %d, got %d\n",                      \
                   __FILE__, __LINE__, _e, _a);                              \
        }                                                                    \
    } while (0)

#define ASSERT_EQ_STR(expected, actual)                                      \
    do {                                                                     \
        const char *_e = (expected), *_a = (actual);                         \
        tests_run++;                                                         \
        if (strcmp(_e, _a) != 0) {                                           \
            tests_failed++;                                                  \
            printf("FAIL %s:%d: expected \"%s\", got \"%s\"\n",              \
                   __FILE__, __LINE__, _e, _a);                              \
        }                                                                    \
    } while (0)

/* Gọi ở cuối main: return TEST_SUMMARY(); */
#define TEST_SUMMARY()                                                       \
    (printf("%d/%d passed\n", tests_run - tests_failed, tests_run),          \
     tests_failed == 0 ? 0 : 1)

#endif