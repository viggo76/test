#include "unity.h"

extern void setUp(void);
extern void tearDown(void);

extern void test_timer_init_sets_state_idle(void);
extern void test_timer_init_sets_correct_duration(void);
extern void test_timer_start_transitions_to_running(void);
extern void test_timer_tick_decrements_remaining(void);
extern void test_timer_tick_at_zero_goes_idle(void);
extern void test_timer_tick_does_nothing_when_paused(void);
extern void test_timer_pause_transitions_to_paused(void);
extern void test_timer_pause_does_nothing_when_idle(void);
extern void test_timer_resume_transitions_to_running(void);
extern void test_timer_resume_does_nothing_when_idle(void);
extern void test_timer_skip_sets_remaining_zero_and_idle(void);
extern void test_timer_remaining_returns_value(void);
extern void test_timer_start_does_nothing_when_running(void);
extern void test_timer_tick_does_nothing_when_idle(void);

extern void test_session_init_starts_with_focus(void);
extern void test_session_init_focus_count_zero(void);
extern void test_session_next_focus_to_short_break(void);
extern void test_session_next_short_break_to_focus(void);
extern void test_session_next_fourth_focus_to_long_break(void);
extern void test_session_next_long_break_resets_cycle(void);
extern void test_session_current_duration_focus(void);
extern void test_session_current_duration_short_break(void);
extern void test_session_current_duration_long_break(void);

extern void test_history_record_writes_to_file(void);
extern void test_history_list_returns_empty_for_no_records(void);
extern void test_history_list_returns_formatted_records(void);
extern void test_history_init_stores_filepath(void);
extern void test_history_multiple_records(void);

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_timer_init_sets_state_idle);
    RUN_TEST(test_timer_init_sets_correct_duration);
    RUN_TEST(test_timer_start_transitions_to_running);
    RUN_TEST(test_timer_tick_decrements_remaining);
    RUN_TEST(test_timer_tick_at_zero_goes_idle);
    RUN_TEST(test_timer_tick_does_nothing_when_paused);
    RUN_TEST(test_timer_pause_transitions_to_paused);
    RUN_TEST(test_timer_pause_does_nothing_when_idle);
    RUN_TEST(test_timer_resume_transitions_to_running);
    RUN_TEST(test_timer_resume_does_nothing_when_idle);
    RUN_TEST(test_timer_skip_sets_remaining_zero_and_idle);
    RUN_TEST(test_timer_remaining_returns_value);
    RUN_TEST(test_timer_start_does_nothing_when_running);
    RUN_TEST(test_timer_tick_does_nothing_when_idle);

    RUN_TEST(test_session_init_starts_with_focus);
    RUN_TEST(test_session_init_focus_count_zero);
    RUN_TEST(test_session_next_focus_to_short_break);
    RUN_TEST(test_session_next_short_break_to_focus);
    RUN_TEST(test_session_next_fourth_focus_to_long_break);
    RUN_TEST(test_session_next_long_break_resets_cycle);
    RUN_TEST(test_session_current_duration_focus);
    RUN_TEST(test_session_current_duration_short_break);
    RUN_TEST(test_session_current_duration_long_break);

    RUN_TEST(test_history_record_writes_to_file);
    RUN_TEST(test_history_list_returns_empty_for_no_records);
    RUN_TEST(test_history_list_returns_formatted_records);
    RUN_TEST(test_history_init_stores_filepath);
    RUN_TEST(test_history_multiple_records);

    return UNITY_END();
}
