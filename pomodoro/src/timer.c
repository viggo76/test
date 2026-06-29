#include "timer.h"

void timer_init(Timer *t, int duration_sec) {
    t->remaining_sec = duration_sec;
    t->total_sec = duration_sec;
    t->state = TIMER_IDLE;
}

void timer_start(Timer *t) {
    if (t->state == TIMER_IDLE) {
        t->state = TIMER_RUNNING;
    }
}

void timer_tick(Timer *t) {
    if (t->state == TIMER_RUNNING) {
        if (t->remaining_sec > 0) {
            t->remaining_sec--;
        }
        if (t->remaining_sec == 0) {
            t->state = TIMER_IDLE;
        }
    }
}

void timer_pause(Timer *t) {
    if (t->state == TIMER_RUNNING) {
        t->state = TIMER_PAUSED;
    }
}

void timer_resume(Timer *t) {
    if (t->state == TIMER_PAUSED) {
        t->state = TIMER_RUNNING;
    }
}

void timer_skip(Timer *t) {
    t->remaining_sec = 0;
    t->state = TIMER_IDLE;
}

int timer_remaining(Timer *t) {
    return t->remaining_sec;
}

TimerState timer_state(Timer *t) {
    return t->state;
}
