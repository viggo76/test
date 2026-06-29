#include "unity.h"
#include "session.h"

void test_session_init_starts_with_focus(void)
{
    Session s;
    session_init(&s);
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_init_focus_count_zero(void)
{
    Session s;
    session_init(&s);
    TEST_ASSERT_EQUAL(0, session_focus_count(&s));
}

void test_session_next_focus_to_short_break(void)
{
    Session s;
    session_init(&s);
    session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_SHORT_BREAK, session_current_type(&s));
}

void test_session_next_short_break_to_focus(void)
{
    Session s;
    session_init(&s);
    session_next(&s);
    session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_next_fourth_focus_to_long_break(void)
{
    Session s;
    session_init(&s);
    session_next(&s); /* focus -> short_break */
    session_next(&s); /* short_break -> focus (count 1) */
    session_next(&s); /* focus -> short_break */
    session_next(&s); /* short_break -> focus (count 2) */
    session_next(&s); /* focus -> short_break */
    session_next(&s); /* short_break -> focus (count 3) */
    session_next(&s); /* focus -> short_break */
    session_next(&s); /* short_break -> focus (count 4) -> should be long_break */
    TEST_ASSERT_EQUAL(SESSION_LONG_BREAK, session_current_type(&s));
}

void test_session_next_long_break_resets_cycle(void)
{
    Session s;
    session_init(&s);
    /* Advance to 4th focus -> long_break */
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s); /* now at long_break */
    session_next(&s); /* should go back to focus */
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_current_duration_focus(void)
{
    Session s;
    session_init(&s);
    int d = session_current_duration(&s);
    TEST_ASSERT(d > 0);
}

void test_session_current_duration_short_break(void)
{
    Session s;
    session_init(&s);
    session_next(&s);
    int d = session_current_duration(&s);
    TEST_ASSERT(d > 0);
}

void test_session_current_duration_long_break(void)
{
    Session s;
    session_init(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s);
    session_next(&s); /* now at long_break */
    int d = session_current_duration(&s);
    TEST_ASSERT(d > 0);
}
