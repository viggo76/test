#include "session.h"

void session_init(Session *s) { (void)s; }
void session_next(Session *s) { (void)s; }
SessionType session_current_type(Session *s) { (void)s; return SESSION_FOCUS; }
int session_current_duration(Session *s) { (void)s; return 0; }
int session_focus_count(Session *s) { (void)s; return 0; }
