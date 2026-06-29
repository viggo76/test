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
