/*
 * Minimal dependency-free C unit test harness.
 */
#ifndef RM_TEST_HARNESS_H
#define RM_TEST_HARNESS_H

#include <stdio.h>
#include <string.h>

static int rm_test_checks;
static int rm_test_failures;

#define TEST_ASSERT(cond)                                                   \
    do {                                                                    \
        rm_test_checks++;                                                   \
        if (!(cond)) {                                                      \
            rm_test_failures++;                                             \
            (void)fprintf(stderr, "%s:%d: assertion failed: %s\n",          \
                          __FILE__, __LINE__, #cond);                       \
        }                                                                   \
    } while (0)

#define TEST_ASSERT_MSG(cond, message)                                      \
    do {                                                                    \
        rm_test_checks++;                                                   \
        if (!(cond)) {                                                      \
            rm_test_failures++;                                             \
            (void)fprintf(stderr, "%s:%d: assertion failed: %s (%s)\n",     \
                          __FILE__, __LINE__, #cond, (message));            \
        }                                                                   \
    } while (0)

#define TEST_ASSERT_EQ_INT(actual, expected)                                \
    do {                                                                    \
        long long rm_a = (long long)(actual);                               \
        long long rm_e = (long long)(expected);                             \
        rm_test_checks++;                                                   \
        if (rm_a != rm_e) {                                                 \
            rm_test_failures++;                                             \
            (void)fprintf(stderr,                                           \
                          "%s:%d: %s == %lld, expected %lld\n",             \
                          __FILE__, __LINE__, #actual, rm_a, rm_e);         \
        }                                                                   \
    } while (0)

#define TEST_ASSERT_EQ_U64(actual, expected)                                \
    do {                                                                    \
        unsigned long long rm_a = (unsigned long long)(actual);             \
        unsigned long long rm_e = (unsigned long long)(expected);           \
        rm_test_checks++;                                                   \
        if (rm_a != rm_e) {                                                 \
            rm_test_failures++;                                             \
            (void)fprintf(stderr,                                           \
                          "%s:%d: %s == %llu, expected %llu\n",             \
                          __FILE__, __LINE__, #actual, rm_a, rm_e);         \
        }                                                                   \
    } while (0)

#define TEST_ASSERT_STR_EQ(actual, expected)                                \
    do {                                                                    \
        const char *rm_a = (actual);                                        \
        const char *rm_e = (expected);                                      \
        rm_test_checks++;                                                   \
        if (rm_a == NULL || rm_e == NULL || strcmp(rm_a, rm_e) != 0) {      \
            rm_test_failures++;                                             \
            (void)fprintf(stderr, "%s:%d: \"%s\" != \"%s\"\n",              \
                          __FILE__, __LINE__,                               \
                          rm_a != NULL ? rm_a : "(null)",                   \
                          rm_e != NULL ? rm_e : "(null)");                  \
        }                                                                   \
    } while (0)

#define TEST_ASSERT_MEM_EQ(actual, expected, length)                        \
    do {                                                                    \
        const void *rm_a = (actual);                                        \
        const void *rm_e = (expected);                                      \
        size_t rm_n = (size_t)(length);                                     \
        rm_test_checks++;                                                   \
        if (rm_a == NULL || rm_e == NULL || memcmp(rm_a, rm_e, rm_n) != 0) {\
            rm_test_failures++;                                             \
            (void)fprintf(stderr, "%s:%d: memory differs (%s)\n",           \
                          __FILE__, __LINE__, #actual);                     \
        }                                                                   \
    } while (0)

#define RUN_TEST(fn)                                                        \
    do {                                                                    \
        int rm_before = rm_test_failures;                                   \
        (void)printf("[ RUN  ] %s\n", #fn);                                 \
        fn();                                                               \
        (void)printf(rm_test_failures == rm_before ? "[ OK   ] %s\n"        \
                                                   : "[ FAIL ] %s\n", #fn); \
    } while (0)

#define RUN_TEST_ARGS(fn, ...)                                              \
    do {                                                                    \
        int rm_before = rm_test_failures;                                   \
        (void)printf("[ RUN  ] %s\n", #fn);                                 \
        fn(__VA_ARGS__);                                                    \
        (void)printf(rm_test_failures == rm_before ? "[ OK   ] %s\n"        \
                                                   : "[ FAIL ] %s\n", #fn); \
    } while (0)

static int rm_test_summary(const char *suite)
{
    (void)printf("%s: %d checks, %d failure(s)\n", suite, rm_test_checks,
                 rm_test_failures);
    return rm_test_failures == 0 ? 0 : 1;
}

#endif /* RM_TEST_HARNESS_H */
