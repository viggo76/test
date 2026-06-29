/* =========================================================================
    Unity - A Test Framework for C
    ThrowTheSwitch.org
    Copyright (c) 2007-25 Mike Karlesky, Mark VanderVoord, & Greg Williams
    SPDX-License-Identifier: MIT
========================================================================= */

#ifndef UNITY_FRAMEWORK_H
#define UNITY_FRAMEWORK_H
#define UNITY

#include <stddef.h>

#define UNITY_VERSION_MAJOR    2
#define UNITY_VERSION_MINOR    6
#define UNITY_VERSION_BUILD    1
#define UNITY_VERSION          ((UNITY_VERSION_MAJOR << 16) | (UNITY_VERSION_MINOR << 8) | UNITY_VERSION_BUILD)

#ifdef __cplusplus
extern "C"
{
#endif

/*-------------------------------------------------------
 * Test Setup / Teardown
 *-------------------------------------------------------*/

void setUp(void);
void tearDown(void);

/*-------------------------------------------------------
 * Assertion Macros
 *-------------------------------------------------------*/

#define TEST_ASSERT(condition)                                      \
    do {                                                            \
        if (!(condition)) {                                         \
            UnityFail("[FAIL] Expected condition to be true",       \
                      __FILE__, __LINE__);                          \
        } else {                                                    \
            UnityPass(__FILE__, __LINE__);                          \
        }                                                           \
    } while (0)

#define TEST_ASSERT_EQUAL(expected, actual)                         \
    do {                                                            \
        if ((expected) != (actual)) {                               \
            UnityFail("[FAIL] Expected " #expected " to equal "     \
                      #actual, __FILE__, __LINE__);                 \
        } else {                                                    \
            UnityPass(__FILE__, __LINE__);                          \
        }                                                           \
    } while (0)

#define TEST_ASSERT_EQUAL_STRING(expected, actual)                  \
    do {                                                            \
        const char *__e = (expected);                               \
        const char *__a = (actual);                                 \
        if (__e == NULL && __a == NULL) {                           \
            UnityPass(__FILE__, __LINE__);                          \
        } else if (__e == NULL || __a == NULL ||                    \
                   UnityStrCompare(__e, __a) != 0) {                \
            UnityFail("[FAIL] Expected string mismatch",            \
                      __FILE__, __LINE__);                          \
        } else {                                                    \
            UnityPass(__FILE__, __LINE__);                          \
        }                                                           \
    } while (0)

/*-------------------------------------------------------
 * Test Runner Macros
 *-------------------------------------------------------*/

#define RUN_TEST(func)                                              \
    do {                                                            \
        setUp();                                                    \
        func();                                                     \
        tearDown();                                                 \
    } while (0)

#define UNITY_BEGIN() UnityBegin()
#define UNITY_END()   UnityEnd()

/*-------------------------------------------------------
 * Internal Functions
 *-------------------------------------------------------*/

int UnityBegin(void);
int UnityEnd(void);
void UnityFail(const char *msg, const char *file, int line);
void UnityPass(const char *file, int line);
int UnityStrCompare(const char *s1, const char *s2);

#ifdef __cplusplus
}
#endif

#endif /* UNITY_FRAMEWORK_H */
