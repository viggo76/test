/* =========================================================================
    Unity - A Test Framework for C (Simplified)
    ThrowTheSwitch.org
    Copyright (c) 2007-25 Mike Karlesky, Mark VanderVoord, & Greg Williams
    SPDX-License-Identifier: MIT
========================================================================= */

#include "unity.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*-------------------------------------------------------
 * Global state
 *-------------------------------------------------------*/

jmp_buf UnityJumpBuf;

int tests_run     = 0;
int tests_passed  = 0;
int tests_failed  = 0;
int tests_ignored = 0;

/*-------------------------------------------------------
 * Core Functions
 *-------------------------------------------------------*/

void UnityBegin(void)
{
    tests_run     = 0;
    tests_passed  = 0;
    tests_failed  = 0;
    tests_ignored = 0;
    printf("\n===== Unity Test Runner =====\n\n");
}

int UnityEnd(void)
{
    printf("\n-----------------------\n");
    printf("%d Tests %d Passed %d Failed %d Ignored\n",
           tests_run, tests_passed, tests_failed, tests_ignored);
    printf("-----------------------\n");
    return (tests_failed > 0) ? 1 : 0;
}

void UnityFail(const char *file, int line, const char *msg)
{
    tests_failed++;
    tests_run++;
    printf("[FAIL] %s:%d: %s\n", file, line, msg ? msg : "Failure");
    longjmp(UnityJumpBuf, 1);
}

void UnityPass(const char *file, int line)
{
    (void)file;
    (void)line;
    tests_passed++;
    tests_run++;
}

void UnityIgnore(const char *file, int line, const char *msg)
{
    tests_ignored++;
    tests_run++;
    printf("[IGNORE] %s:%d: %s\n", file, line, msg ? msg : "Test ignored");
}

/*-------------------------------------------------------
 * String Comparison
 *-------------------------------------------------------*/

int UnityStrCompare(const char *s1, const char *s2)
{
    if (s1 == NULL && s2 == NULL) return 0;
    if (s1 == NULL || s2 == NULL) return -1;
    return strcmp(s1, s2);
}
