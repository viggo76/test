/* =========================================================================
    Unity - A Test Framework for C
    ThrowTheSwitch.org
    Copyright (c) 2007-25 Mike Karlesky, Mark VanderVoord, & Greg Williams
    SPDX-License-Identifier: MIT
========================================================================= */

#include "unity.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/*-------------------------------------------------------
 * Internal State
 *-------------------------------------------------------*/

static int TestsPassed = 0;
static int TestsFailed = 0;
static int TestCount = 0;

/*-------------------------------------------------------
 * Core Functions
 *-------------------------------------------------------*/

int UnityBegin(void)
{
    TestsPassed = 0;
    TestsFailed = 0;
    TestCount = 0;
    return 0;
}

int UnityEnd(void)
{
    printf("\n-----------------------\n");
    printf("%d Tests %d Passed %d Failed\n",
           TestsPassed + TestsFailed, TestsPassed, TestsFailed);
    printf("-----------------------\n");
    return TestsFailed > 0 ? 1 : 0;
}

void UnityFail(const char *msg, const char *file, int line)
{
    (void)file;
    TestsFailed++;
    TestCount++;
    printf("[FAIL] %s (line %d)\n", msg, line);
}

void UnityPass(const char *file, int line)
{
    (void)file;
    (void)line;
    TestsPassed++;
    TestCount++;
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
