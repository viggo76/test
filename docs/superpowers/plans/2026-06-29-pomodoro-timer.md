# Pomodoro Timer Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a terminal-based Pomodoro timer in C with TDD using the Unity test framework.

**Architecture:** Five modules — timer (state machine), session (cycle manager), history (text file), tui (ANSI escape + Console API), main (event loop). Core logic (timer/session/history) is pure and TDD-testable; tui and main are manually verified.

**Tech Stack:** C11, GCC 16.1.0 (w64devkit), GNU Make, Unity test framework (vendored)

## Global Constraints

- C11 standard, compile with `-std=c11 -Wall -Wextra -pedantic`
- Unity framework vendored as single `unity.c` + `unity.h`
- TDD: write failing test → minimal implementation → pass → refactor
- No external dependencies beyond w64devkit and Unity
- History file: `pomodoro_history.txt` in project root

---

## File Structure

```
pomodoro/
├── src/
│   ├── timer.h
│   ├── timer.c
│   ├── session.h
│   ├── session.c
│   ├── history.h
│   ├── history.c
│   ├── tui.h
│   ├── tui.c
│   └── main.c
├── test/
│   ├── unity.h
│   ├── unity.c
│   ├── test_timer.c
│   ├── test_session.c
│   ├── test_history.c
│   └── test_runner.c
├── Makefile
```

---

### Task 1: Project Scaffolding

**Files:**
- Create: `pomodoro/Makefile`
- Create: `pomodoro/test/unity.h`
- Create: `pomodoro/test/unity.c`
- Create: `pomodoro/test/test_runner.c`
- Create: `pomodoro/src/timer.h` (stub)
- Create: `pomodoro/src/timer.c` (stub)
- Create: `pomodoro/src/session.h` (stub)
- Create: `pomodoro/src/session.c` (stub)
- Create: `pomodoro/src/history.h` (stub)
- Create: `pomodoro/src/history.c` (stub)
- Create: `pomodoro/src/tui.h` (stub)
- Create: `pomodoro/src/tui.c` (stub)
- Create: `pomodoro/src/main.c` (stub)

**Interfaces:**
- Consumes: nothing
- Produces: build system for `make test` and `make pomodoro`, all stub files

- [ ] **Step 1: Create directory structure**

```bash
mkdir -p pomodoro/src pomodoro/test
```

- [ ] **Step 2: Download Unity framework**

Download `unity.c` and `unity.h` from the Unity test framework repository (ThrowTheSwitch/Unity) to `pomodoro/test/`.

```bash
curl -sL https://raw.githubusercontent.com/ThrowTheSwitch/Unity/v2.6.1/src/unity.c -o pomodoro/test/unity.c
curl -sL https://raw.githubusercontent.com/ThrowTheSwitch/Unity/v2.6.1/src/unity.h -o pomodoro/test/unity.h
```

- [ ] **Step 3: Create Makefile**

```makefile
CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic
SRC_DIR = src
TEST_DIR = test
BUILD_DIR = build

# Unity
UNITY_SRC = $(TEST_DIR)/unity.c
UNITY_OBJ = $(BUILD_DIR)/unity.o

# Source files
SRC_FILES = $(wildcard $(SRC_DIR)/*.c)
MAIN_SRC = $(SRC_DIR)/main.c
SRC_NO_MAIN = $(filter-out $(MAIN_SRC), $(SRC_FILES))
SRC_OBJS = $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRC_NO_MAIN))

# Test files
TEST_FILES = $(filter-out $(TEST_DIR)/test_runner.c $(TEST_DIR)/unity.c, $(wildcard $(TEST_DIR)/*.c))
TEST_RUNNER = $(TEST_DIR)/test_runner.c

# Targets
.PHONY: all test clean

all: pomodoro

pomodoro: $(MAIN_SRC) $(SRC_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/%.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(UNITY_OBJ): $(UNITY_SRC) $(TEST_DIR)/unity.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -Wno-unused-parameter -c -o $@ $<

$(BUILD_DIR)/test_%.o: $(TEST_DIR)/test_%.c $(TEST_DIR)/unity.h
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -Wno-unused-parameter -I$(TEST_DIR) -c -o $@ $<

test: $(TEST_RUNNER) $(UNITY_OBJ) $(SRC_OBJS) $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_FILES))
	$(CC) $(CFLAGS) -Wno-unused-parameter -I$(TEST_DIR) -o build/test_runner $(TEST_RUNNER) $(UNITY_OBJ) $(SRC_OBJS) $(patsubst $(TEST_DIR)/%.c, $(BUILD_DIR)/%.o, $(TEST_FILES))
	./build/test_runner

clean:
	rm -rf $(BUILD_DIR) pomodoro.exe
```

- [ ] **Step 4: Create header stubs**

`pomodoro/src/timer.h`:
```c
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
```

`pomodoro/src/session.h`:
```c
#ifndef SESSION_H
#define SESSION_H

typedef enum { SESSION_FOCUS, SESSION_SHORT_BREAK, SESSION_LONG_BREAK } SessionType;

typedef struct {
    SessionType current_type;
    int focus_count;
} Session;

void session_init(Session *s);
void session_next(Session *s);
SessionType session_current_type(Session *s);
int session_current_duration(Session *s);
int session_focus_count(Session *s);

#endif
```

`pomodoro/src/history.h`:
```c
#ifndef HISTORY_H
#define HISTORY_H

typedef struct {
    char filepath[256];
} History;

void history_init(History *h, const char *filepath);
void history_record(History *h, const char *type, int duration, int completed);
int history_list(History *h, int count, char *buffer, int bufsize);

#endif
```

`pomodoro/src/tui.h`:
```c
#ifndef TUI_H
#define TUI_H

#include "timer.h"
#include "session.h"

void tui_init(void);
void tui_cleanup(void);
void tui_render(Timer *timer, Session *session);
int tui_get_input(void);

#endif
```

- [ ] **Step 5: Create implementation stubs (empty functions, return defaults)**

`pomodoro/src/timer.c`:
```c
#include "timer.h"

void timer_init(Timer *t, int duration_sec) { (void)t; (void)duration_sec; }
void timer_start(Timer *t) { (void)t; }
void timer_tick(Timer *t) { (void)t; }
void timer_pause(Timer *t) { (void)t; }
void timer_resume(Timer *t) { (void)t; }
void timer_skip(Timer *t) { (void)t; }
int timer_remaining(Timer *t) { (void)t; return 0; }
TimerState timer_state(Timer *t) { (void)t; return TIMER_IDLE; }
```

`pomodoro/src/session.c`:
```c
#include "session.h"

void session_init(Session *s) { (void)s; }
void session_next(Session *s) { (void)s; }
SessionType session_current_type(Session *s) { (void)s; return SESSION_FOCUS; }
int session_current_duration(Session *s) { (void)s; return 0; }
int session_focus_count(Session *s) { (void)s; return 0; }
```

`pomodoro/src/history.c`:
```c
#include "history.h"
#include <string.h>

void history_init(History *h, const char *filepath) {
    if (filepath) {
        strncpy(h->filepath, filepath, 255);
        h->filepath[255] = '\0';
    }
}
void history_record(History *h, const char *type, int duration, int completed) {
    (void)h; (void)type; (void)duration; (void)completed;
}
int history_list(History *h, int count, char *buffer, int bufsize) {
    (void)h; (void)count; (void)buffer;
    if (buffer && bufsize > 0) buffer[0] = '\0';
    return 0;
}
```

`pomodoro/src/tui.c`:
```c
#include "tui.h"

void tui_init(void) {}
void tui_cleanup(void) {}
void tui_render(Timer *timer, Session *session) { (void)timer; (void)session; }
int tui_get_input(void) { return -1; }
```

- [ ] **Step 6: Create main.c stub**

`pomodoro/src/main.c`:
```c
int main(void) {
    return 0;
}
```

- [ ] **Step 7: Create test_runner.c**

`pomodoro/test/test_runner.c`:
```c
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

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
```

- [ ] **Step 8: Verify build compiles (tests fail)**

Run: `cd pomodoro && make test`
Expected: compilation succeeds but all tests fail (stubs return defaults)

---

### Task 2: Timer Module — TDD

**Files:**
- Create: `pomodoro/test/test_timer.c`
- Modify: `pomodoro/src/timer.c`

**Interfaces:**
- Consumes: `Timer` struct, `TimerState` enum from `timer.h`
- Produces: full `timer_init`, `timer_start`, `timer_tick`, `timer_pause`, `timer_resume`, `timer_skip`, `timer_remaining`, `timer_state` implementations

- [ ] **Step 1: Write test file — RED phase (all timer tests at once since they share the same compile unit)**

`pomodoro/test/test_timer.c`:
```c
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
```

- [ ] **Step 2: Run tests — verify all timer tests FAIL**

Run: `cd pomodoro && make test`
Expected: all 14 timer tests fail

- [ ] **Step 3: Implement timer.c — GREEN phase**

`pomodoro/src/timer.c`:
```c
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
```

- [ ] **Step 4: Run tests — verify all timer tests PASS**

Run: `cd pomodoro && make test`
Expected: all 14 timer tests pass

---

### Task 3: Session Module — TDD

**Files:**
- Create: `pomodoro/test/test_session.c`
- Modify: `pomodoro/src/session.c`

**Interfaces:**
- Consumes: `Session` struct, `SessionType` enum from `session.h`
- Produces: full `session_init`, `session_next`, `session_current_type`, `session_current_duration`, `session_focus_count` implementations

- [ ] **Step 1: Write test file — RED phase**

`pomodoro/test/test_session.c`:
```c
#include "unity.h"
#include "../src/session.h"

static Session s;

void setUp(void) { session_init(&s); }
void tearDown(void) {}

void test_session_init_starts_with_focus(void) {
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_init_focus_count_zero(void) {
    TEST_ASSERT_EQUAL(0, session_focus_count(&s));
}

void test_session_next_focus_to_short_break(void) {
    session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_SHORT_BREAK, session_current_type(&s));
}

void test_session_next_short_break_to_focus(void) {
    session_next(&s);
    session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_next_fourth_focus_to_long_break(void) {
    for (int i = 0; i < 7; i++) session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_LONG_BREAK, session_current_type(&s));
}

void test_session_next_long_break_resets_cycle(void) {
    for (int i = 0; i < 8; i++) session_next(&s);
    TEST_ASSERT_EQUAL(SESSION_FOCUS, session_current_type(&s));
}

void test_session_current_duration_focus(void) {
    TEST_ASSERT_EQUAL(1500, session_current_duration(&s));
}

void test_session_current_duration_short_break(void) {
    session_next(&s);
    TEST_ASSERT_EQUAL(300, session_current_duration(&s));
}

void test_session_current_duration_long_break(void) {
    for (int i = 0; i < 7; i++) session_next(&s);
    TEST_ASSERT_EQUAL(900, session_current_duration(&s));
}
```

- [ ] **Step 2: Run tests — verify session tests FAIL**

Run: `cd pomodoro && make test`
Expected: 9 session tests fail

- [ ] **Step 3: Implement session.c — GREEN phase**

`pomodoro/src/session.c`:
```c
#include "session.h"

#define FOCUS_DURATION        1500
#define SHORT_BREAK_DURATION   300
#define LONG_BREAK_DURATION    900
#define FOCUS_PER_CYCLE          4

void session_init(Session *s) {
    s->current_type = SESSION_FOCUS;
    s->focus_count = 0;
}

void session_next(Session *s) {
    switch (s->current_type) {
    case SESSION_FOCUS:
        s->focus_count++;
        if (s->focus_count % FOCUS_PER_CYCLE == 0) {
            s->current_type = SESSION_LONG_BREAK;
        } else {
            s->current_type = SESSION_SHORT_BREAK;
        }
        break;
    case SESSION_SHORT_BREAK:
        s->current_type = SESSION_FOCUS;
        break;
    case SESSION_LONG_BREAK:
        s->current_type = SESSION_FOCUS;
        break;
    }
}

SessionType session_current_type(Session *s) {
    return s->current_type;
}

int session_current_duration(Session *s) {
    switch (s->current_type) {
    case SESSION_FOCUS:       return FOCUS_DURATION;
    case SESSION_SHORT_BREAK: return SHORT_BREAK_DURATION;
    case SESSION_LONG_BREAK:  return LONG_BREAK_DURATION;
    default:                  return 0;
    }
}

int session_focus_count(Session *s) {
    return s->focus_count;
}
```

- [ ] **Step 4: Run tests — verify all tests PASS**

Run: `cd pomodoro && make test`
Expected: all 23 tests pass (14 timer + 9 session)

---

### Task 4: History Module — TDD

**Files:**
- Create: `pomodoro/test/test_history.c`
- Modify: `pomodoro/src/history.c`

**Interfaces:**
- Consumes: `History` struct from `history.h`
- Produces: full `history_init`, `history_record`, `history_list` implementations

- [ ] **Step 1: Write test file — RED phase**

`pomodoro/test/test_history.c`:
```c
#include "unity.h"
#include "../src/history.h"
#include <stdio.h>
#include <string.h>

static History h;
static char buffer[1024];

void setUp(void) {
    history_init(&h, "test_history.txt");
    memset(buffer, 0, sizeof(buffer));
}

void tearDown(void) {
    remove("test_history.txt");
}

void test_history_init_stores_filepath(void) {
    TEST_ASSERT_EQUAL_STRING("test_history.txt", h.filepath);
}

void test_history_list_returns_empty_for_no_records(void) {
    remove("test_history.txt");
    int count = history_list(&h, 5, buffer, sizeof(buffer));
    TEST_ASSERT_EQUAL(0, count);
    TEST_ASSERT_EQUAL_STRING("", buffer);
}

void test_history_record_writes_to_file(void) {
    history_record(&h, "FOCUS", 1500, 1);
    int count = history_list(&h, 5, buffer, sizeof(buffer));
    TEST_ASSERT(count > 0);
    TEST_ASSERT(strstr(buffer, "FOCUS") != NULL);
    TEST_ASSERT(strstr(buffer, "1500") != NULL);
}

void test_history_list_returns_formatted_records(void) {
    history_record(&h, "FOCUS", 1500, 1);
    int count = history_list(&h, 1, buffer, sizeof(buffer));
    TEST_ASSERT(count > 0);
    TEST_ASSERT(strstr(buffer, "|FOCUS|1500|1") != NULL);
}

void test_history_multiple_records(void) {
    history_record(&h, "FOCUS", 1500, 1);
    history_record(&h, "SHORT_BREAK", 300, 1);
    history_record(&h, "FOCUS", 1500, 0);
    int count = history_list(&h, 10, buffer, sizeof(buffer));
    TEST_ASSERT(count > 0);
    TEST_ASSERT(strstr(buffer, "FOCUS") != NULL);
    TEST_ASSERT(strstr(buffer, "SHORT_BREAK") != NULL);
}
```

- [ ] **Step 2: Run tests — verify history tests FAIL**

Run: `cd pomodoro && make test`
Expected: 5 history tests fail

- [ ] **Step 3: Implement history.c — GREEN phase**

`pomodoro/src/history.c`:
```c
#include "history.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

void history_init(History *h, const char *filepath) {
    if (filepath) {
        strncpy(h->filepath, filepath, 255);
        h->filepath[255] = '\0';
    }
}

void history_record(History *h, const char *type, int duration, int completed) {
    FILE *fp = fopen(h->filepath, "a");
    if (!fp) return;

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(fp, "%s|%s|%d|%d\n", timestamp, type, duration, completed);
    fclose(fp);
}

int history_list(History *h, int count, char *buffer, int bufsize) {
    if (!buffer || bufsize <= 0) return 0;
    buffer[0] = '\0';

    FILE *fp = fopen(h->filepath, "r");
    if (!fp) return 0;

    char **lines = NULL;
    int total = 0;
    int cap = 0;
    char line[512];

    while (fgets(line, sizeof(line), fp)) {
        if (total >= cap) {
            cap = cap == 0 ? 64 : cap * 2;
            lines = realloc(lines, (size_t)cap * sizeof(char *));
            if (!lines) { fclose(fp); return 0; }
        }
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';
        lines[total] = strdup(line);
        if (!lines[total]) { fclose(fp); return 0; }
        total++;
    }
    fclose(fp);

    int start = total - count;
    if (start < 0) start = 0;

    int pos = 0;
    for (int i = start; i < total; i++) {
        int needed = (int)strlen(lines[i]) + 2;
        if (pos + needed >= bufsize) break;
        if (pos > 0) {
            strncat(buffer + pos, "\n", bufsize - pos - 1);
            pos++;
        }
        strncat(buffer + pos, lines[i], bufsize - pos - 1);
        pos += (int)strlen(lines[i]);
    }

    for (int i = 0; i < total; i++) free(lines[i]);
    free(lines);
    return start < total ? total - start : 0;
}
```

- [ ] **Step 4: Run tests — verify all tests PASS**

Run: `cd pomodoro && make test`
Expected: all 28 tests pass (14 timer + 9 session + 5 history)

---

### Task 5: TUI Module

**Files:**
- Modify: `pomodoro/src/tui.c`
- Modify: `pomodoro/src/tui.h`

**Interfaces:**
- Consumes: `Timer`, `Session` from `timer.h`/`session.h`, Windows Console API
- Produces: `tui_init`, `tui_cleanup`, `tui_render`, `tui_get_input`

- [ ] **Step 1: Implement tui.h (if changed from stub)**

Interface is already defined in stub. No changes needed.

- [ ] **Step 2: Implement tui.c**

`pomodoro/src/tui.c`:
```c
#include "tui.h"
#include <windows.h>
#include <stdio.h>

static HANDLE hStdin;
static HANDLE hStdout;
static DWORD original_console_mode;
static DWORD original_input_mode;

void tui_init(void) {
    hStdin = GetStdHandle(STD_INPUT_HANDLE);
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    GetConsoleMode(hStdout, &original_console_mode);
    GetConsoleMode(hStdin, &original_input_mode);

    DWORD mode = ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hStdout, mode);

    mode = original_input_mode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    SetConsoleMode(hStdin, mode);

    printf("\033[?25l");
    fflush(stdout);
}

void tui_cleanup(void) {
    printf("\033[?25h");
    fflush(stdout);
    SetConsoleMode(hStdout, original_console_mode);
    SetConsoleMode(hStdin, original_input_mode);
}

void tui_render(Timer *timer, Session *session) {
    int remaining = timer_remaining(timer);
    int min = remaining / 60;
    int sec = remaining % 60;
    TimerState state = timer_state(timer);
    SessionType type = session_current_type(session);

    const char *color = "\033[31m";
    const char *status = "???";
    const char *session_name = "???";

    switch (type) {
    case SESSION_FOCUS:
        color = "\033[31m";
        session_name = "专注";
        break;
    case SESSION_SHORT_BREAK:
        color = "\033[32m";
        session_name = "短休息";
        break;
    case SESSION_LONG_BREAK:
        color = "\033[32m";
        session_name = "长休息";
        break;
    }

    switch (state) {
    case TIMER_RUNNING: status = "运行中"; break;
    case TIMER_PAUSED:  status = "已暂停"; break;
    case TIMER_IDLE:    status = "已结束"; break;
    }

    int focus = session_focus_count(session);
    int cycle_pos = (focus % 4) + (type != SESSION_FOCUS ? 1 : 0);

    printf("\033[2J\033[H");

    printf("\033[1m  Pomodoro\033[0m\n\n");

    printf("     %s%02d:%02d\033[0m\n\n", color, min, sec);

    printf("  \347\212\266\346\200\201: %s  \344\274\232\350\257\235: %s (%d/4)\n\n", status, session_name, cycle_pos <= 4 ? cycle_pos : 4);

    printf("  [\347\251\272\346\240\274] \346\232\202\345\201\234/\347\273\247\347\273\255\n");
    printf("  [s] \350\267\263\350\277\207\n");
    printf("  [q] \351\200\200\345\207\272\n");
    printf("  [h] \346\237\245\347\234\213\345\216\206\345\217\262\n");

    fflush(stdout);
}

int tui_get_input(void) {
    DWORD events;
    INPUT_RECORD record;
    if (PeekConsoleInput(hStdin, &record, 1, &events) && events > 0) {
        if (record.EventType == KEY_EVENT && record.Event.KeyEvent.bKeyDown) {
            ReadConsoleInput(hStdin, &record, 1, &events);
            return record.Event.KeyEvent.uChar.AsciiChar;
        }
        ReadConsoleInput(hStdin, &record, 1, &events);
    }
    return -1;
}
```

- [ ] **Step 3: Manual smoke test — verify TUI renders**

Write a temporary test program `pomodoro/test/test_tui_manual.c`:
```c
#include "../src/timer.h"
#include "../src/session.h"
#include "../src/tui.h"
#include <windows.h>

int main(void) {
    Timer t;
    Session s;
    timer_init(&t, 1500);
    timer_start(&t);
    session_init(&s);

    tui_init();
    for (int i = 0; i < 5; i++) {
        timer_tick(&t);
        tui_render(&t, &s);
        Sleep(200);
    }
    tui_cleanup();
    return 0;
}
```

Run: `cd pomodoro && gcc -std=c11 -o test_tui_manual test/test_tui_manual.c src/timer.c src/session.c src/tui.c && ./test_tui_manual`

Expected: terminal shows colored countdown counting down from 24:55, no error.
Then clean up: delete the manual test program.

---

### Task 6: Main Integration

**Files:**
- Modify: `pomodoro/src/main.c`

**Interfaces:**
- Consumes: all modules' public interfaces
- Produces: working `pomodoro.exe`

- [ ] **Step 1: Implement main.c event loop**

`pomodoro/src/main.c`:
```c
#include "timer.h"
#include "session.h"
#include "history.h"
#include "tui.h"
#include <windows.h>
#include <stdio.h>

#define HISTORY_FILE "pomodoro_history.txt"

static void show_history(History *h) {
    char buf[4096];
    int count = history_list(h, 20, buf, sizeof(buf));
    printf("\033[2J\033[H");
    printf("\033[1m  \345\216\206\345\217\262\350\256\260\345\275\225\033[0m\n\n");
    if (count == 0) {
        printf("  \346\232\202\346\227\240\350\256\260\345\275\225\n");
    } else {
        printf("%s\n", buf);
    }
    printf("\n\n  \346\214\211\344\273\273\346\204\217\351\224\256\350\277\224\345\233\236...\n");
    fflush(stdout);
    while (tui_get_input() < 0) { Sleep(10); }
}

int main(void) {
    Timer timer;
    Session session;
    History history;

    session_init(&session);
    history_init(&history, HISTORY_FILE);
    timer_init(&timer, session_current_duration(&session));

    tui_init();

    int running = 1;
    int auto_advance = 0;

    while (running) {
        tui_render(&timer, &session);

        int ch = tui_get_input();
        switch (ch) {
        case ' ':
            if (timer_state(&timer) == TIMER_RUNNING)
                timer_pause(&timer);
            else if (timer_state(&timer) == TIMER_PAUSED)
                timer_resume(&timer);
            else if (timer_state(&timer) == TIMER_IDLE) {
                timer_init(&timer, session_current_duration(&session));
                timer_start(&timer);
            }
            break;
        case 's':
            if (timer_state(&timer) == TIMER_IDLE) break;
            history_record(&history,
                session_current_type(&session) == SESSION_FOCUS ? "FOCUS" :
                session_current_type(&session) == SESSION_SHORT_BREAK ? "SHORT_BREAK" : "LONG_BREAK",
                session_current_duration(&session) - timer_remaining(&timer), 0);
            timer_skip(&timer);
            auto_advance = 1;
            break;
        case 'h':
            show_history(&history);
            break;
        case 'q':
            running = 0;
            break;
        }

        if (timer_state(&timer) == TIMER_RUNNING) {
            timer_tick(&timer);
        }

        if (timer_state(&timer) == TIMER_IDLE && auto_advance) {
            auto_advance = 0;
        }
        if (timer_state(&timer) == TIMER_IDLE && !auto_advance) {
            history_record(&history,
                session_current_type(&session) == SESSION_FOCUS ? "FOCUS" :
                session_current_type(&session) == SESSION_SHORT_BREAK ? "SHORT_BREAK" : "LONG_BREAK",
                session_current_duration(&session), 1);
            session_next(&session);
            timer_init(&timer, session_current_duration(&session));
            timer_start(&timer);
            printf("\a");
        }

        Sleep(1000);
    }

    tui_cleanup();
    return 0;
}
```

- [ ] **Step 2: Build and run**

Run: `cd pomodoro && make && ./pomodoro`
Expected: full interactive Pomodoro timer running. Test all keys: space (pause/resume), s (skip), h (history), q (quit). Verify history file `pomodoro_history.txt` is created with records.

---

## Verification

1. **Unit tests**: `make test` — all 28 tests pass
2. **TUI manual**: launch app, verify colored countdown displays
3. **Interaction**: press space to pause/resume, s to skip, h to show history, q to quit
4. **Auto-advance**: let timer run to 0 (or set short duration for testing), verify it auto-advances to next session type
5. **History**: check `pomodoro_history.txt` has properly formatted records after completing and skipping sessions
6. **Edge cases**: skip from IDLE state (no-op), pause from IDLE (no-op), resume from IDLE (no-op)
