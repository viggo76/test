#include "timer.h"

void timer_init(Timer *t, int duration_sec) { (void)t; (void)duration_sec; }
void timer_start(Timer *t) { (void)t; }
void timer_tick(Timer *t) { (void)t; }
void timer_pause(Timer *t) { (void)t; }
void timer_resume(Timer *t) { (void)t; }
void timer_skip(Timer *t) { (void)t; }
int timer_remaining(Timer *t) { (void)t; return 0; }
TimerState timer_state(Timer *t) { (void)t; return TIMER_IDLE; }
