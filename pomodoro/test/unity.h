/* =========================================================================
    Unity - A Test Framework for C (Simplified)
    ThrowTheSwitch.org
    Copyright (c) 2007-25 Mike Karlesky, Mark VanderVoord, & Greg Williams
    SPDX-License-Identifier: MIT
========================================================================= */

#ifndef UNITY_FRAMEWORK_H
#define UNITY_FRAMEWORK_H
#define UNITY

#include <stddef.h>
#include <setjmp.h>

#ifdef __cplusplus
extern "C"
{
#endif

/*-------------------------------------------------------
 * Long-jump buffer for test failure handling
 *-------------------------------------------------------*/

extern jmp_buf UnityJumpBuf;

/*-------------------------------------------------------
 * Global counters
 *-------------------------------------------------------*/

extern int tests_run;
extern int tests_passed;
extern int tests_failed;
extern int tests_ignored;

/*-------------------------------------------------------
 * Test Setup / Teardown (user must provide)
 *-------------------------------------------------------*/

void setUp(void);
void tearDown(void);

/*-------------------------------------------------------
 * Internal API
 *-------------------------------------------------------*/

void UnityBegin(void);
int  UnityEnd(void);
void UnityFail(const char *file, int line, const char *msg);
void UnityPass(const char *file, int line);
void UnityIgnore(const char *file, int line, const char *msg);
int  UnityStrCompare(const char *s1, const char *s2);

/*-------------------------------------------------------
 * Runner Macros
 *-------------------------------------------------------*/

#define UNITY_BEGIN()   UnityBegin()

#define UNITY_END()     UnityEnd()

#define RUN_TEST(func)                                                  \
    do {                                                                \
        setUp();                                                        \
        if (setjmp(UnityJumpBuf) == 0) {                                \
            func();                                                     \
        }                                                               \
        tearDown();                                                     \
    } while (0)

#define TEST_IGNORE()                                                   \
    do {                                                                \
        UnityIgnore(__FILE__, __LINE__, NULL);                          \
    } while (0)

/*-------------------------------------------------------
 * Assertion Macros
 *-------------------------------------------------------*/

#define TEST_ASSERT(condition)                                          \
    do {                                                                \
        if (!(condition)) {                                             \
            UnityFail(__FILE__, __LINE__,                               \
                      "Expected " #condition " to be true");            \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_TRUE(condition)                                     \
    do {                                                                \
        if (!(condition)) {                                             \
            UnityFail(__FILE__, __LINE__, "Expected TRUE");             \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_FALSE(condition)                                    \
    do {                                                                \
        if ((condition)) {                                              \
            UnityFail(__FILE__, __LINE__, "Expected FALSE");            \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_EQUAL(expected, actual)                             \
    do {                                                                \
        if ((expected) != (actual)) {                                   \
            UnityFail(__FILE__, __LINE__,                               \
                      "Values not equal");                              \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_EQUAL_INT(expected, actual) \
    TEST_ASSERT_EQUAL(expected, actual)

#define TEST_ASSERT_EQUAL_STRING(expected, actual)                      \
    do {                                                                \
        const char *_e = (expected);                                    \
        const char *_a = (actual);                                      \
        if (_e == NULL && _a == NULL) {                                 \
            UnityPass(__FILE__, __LINE__);                              \
        } else if (_e == NULL || _a == NULL ||                          \
                   UnityStrCompare(_e, _a) != 0) {                      \
            UnityFail(__FILE__, __LINE__, "String mismatch");           \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_NULL(ptr)                                           \
    do {                                                                \
        if ((ptr) != NULL) {                                            \
            UnityFail(__FILE__, __LINE__, "Expected NULL");             \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_NOT_NULL(ptr)                                       \
    do {                                                                \
        if ((ptr) == NULL) {                                            \
            UnityFail(__FILE__, __LINE__, "Expected NOT NULL");         \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#define TEST_ASSERT_INT_WITHIN(delta, expected, actual)                 \
    do {                                                                \
        int _d = (delta);                                               \
        int _e = (expected);                                            \
        int _a = (actual);                                              \
        int _diff = _a - _e;                                            \
        if (_diff < -_d || _diff > _d) {                                \
            UnityFail(__FILE__, __LINE__,                               \
                      "Value not within delta of expected");            \
        } else {                                                        \
            UnityPass(__FILE__, __LINE__);                              \
        }                                                               \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif /* UNITY_FRAMEWORK_H */
