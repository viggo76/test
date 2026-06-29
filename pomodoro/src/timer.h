#ifndef TIMER_H
#define TIMER_H

typedef enum { TIMER_IDLE, TIMER_RUNNING, TIMER_PAUSED } TimerState;

typedef struct {
    int remaining_sec;
    int total_sec;
    TimerState state;
} Timer;

void timer_init(Timer *t, int duration_sec);
void timer_start(Timer *t);
void timer_tick(Timer *t);
void timer_pause(Timer *t);
void timer_resume(Timer *t);
void timer_skip(Timer *t);
int timer_remaining(Timer *t);
TimerState timer_state(Timer *t);

#endif
