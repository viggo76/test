#include "unity.h"
#include "../src/timer.h"

static Timer t;

void setUp(void) { timer_init(&t, 1500); }
void tearDown(void) {}

void test_timer_init_sets_state_idle(void) {
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_init_sets_correct_duration(void) {
    TEST_ASSERT_EQUAL(1500, timer_remaining(&t));
}

void test_timer_start_transitions_to_running(void) {
    timer_start(&t);
    TEST_ASSERT_EQUAL(TIMER_RUNNING, timer_state(&t));
}

void test_timer_tick_decrements_remaining(void) {
    timer_start(&t);
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(before - 1, timer_remaining(&t));
}

void test_timer_tick_at_zero_goes_idle(void) {
    Timer t2;
    timer_init(&t2, 1);
    timer_start(&t2);
    timer_tick(&t2);
    TEST_ASSERT_EQUAL(0, timer_remaining(&t2));
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t2));
}

void test_timer_tick_does_nothing_when_paused(void) {
    timer_start(&t);
    timer_pause(&t);
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(before, timer_remaining(&t));
}

void test_timer_pause_transitions_to_paused(void) {
    timer_start(&t);
    timer_pause(&t);
    TEST_ASSERT_EQUAL(TIMER_PAUSED, timer_state(&t));
}

void test_timer_pause_does_nothing_when_idle(void) {
    timer_pause(&t);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_resume_transitions_to_running(void) {
    timer_start(&t);
    timer_pause(&t);
    timer_resume(&t);
    TEST_ASSERT_EQUAL(TIMER_RUNNING, timer_state(&t));
}

void test_timer_resume_does_nothing_when_idle(void) {
    timer_resume(&t);
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_skip_sets_remaining_zero_and_idle(void) {
    timer_start(&t);
    timer_skip(&t);
    TEST_ASSERT_EQUAL(0, timer_remaining(&t));
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}

void test_timer_remaining_returns_value(void) {
    TEST_ASSERT_EQUAL(1500, timer_remaining(&t));
    timer_start(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(1499, timer_remaining(&t));
}

void test_timer_start_does_nothing_when_running(void) {
    timer_start(&t);
    timer_tick(&t);
    int before = timer_remaining(&t);
    timer_start(&t);
    TEST_ASSERT_EQUAL(before, timer_remaining(&t));
}

void test_timer_tick_does_nothing_when_idle(void) {
    int before = timer_remaining(&t);
    timer_tick(&t);
    TEST_ASSERT_EQUAL(before, timer_remaining(&t));
    TEST_ASSERT_EQUAL(TIMER_IDLE, timer_state(&t));
}
