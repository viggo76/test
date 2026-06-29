#include "unity.h"
#include "timer.h"

void test_timer_init_sets_state_idle(void)
{
    Timer t;
    timer_init(&t, 1500);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_init_sets_correct_duration(void)
{
    Timer t;
    timer_init(&t, 300);
    /* Stub: remaining always returns 0, so this will fail */
    TEST_ASSERT_EQUAL(300, timer_remaining(&t));
}

void test_timer_start_transitions_to_running(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    TEST_ASSERT_EQUAL(TIMER_RUNNING, timer_state(&t));
}

void test_timer_tick_decrements_remaining(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT(timer_remaining(&t) < before);
}

void test_timer_tick_at_zero_goes_idle(void)
{
    Timer t;
    timer_init(&t, 1);
    timer_start(&t);
    timer_tick(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_tick_does_nothing_when_paused(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    timer_pause(&t);
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(before, timer_remaining(&t));
}

void test_timer_pause_transitions_to_paused(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    timer_pause(&t);
    TEST_ASSERT_EQUAL(TIMER_PAUSED, timer_state(&t));
}

void test_timer_pause_does_nothing_when_idle(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_pause(&t);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_resume_transitions_to_running(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    timer_pause(&t);
    timer_resume(&t);
    TEST_ASSERT_EQUAL(TIMER_RUNNING, timer_state(&t));
}

void test_timer_resume_does_nothing_when_idle(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_resume(&t);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_skip_sets_remaining_zero_and_idle(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    timer_skip(&t);
    TEST_ASSERT_EQUAL(0, timer_remaining(&t));
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_remaining_returns_value(void)
{
    Timer t;
    timer_init(&t, 1500);
    int r = timer_remaining(&t);
    TEST_ASSERT(r >= 0);
}

void test_timer_start_does_nothing_when_running(void)
{
    Timer t;
    timer_init(&t, 1500);
    timer_start(&t);
    timer_start(&t);
    TEST_ASSERT_EQUAL(TIMER_RUNNING, timer_state(&t));
}

void test_timer_tick_does_nothing_when_idle(void)
{
    Timer t;
    timer_init(&t, 1500);
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(before, timer_remaining(&t));
}
