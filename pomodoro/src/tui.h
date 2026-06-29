#ifndef TUI_H
#define TUI_H

#include "timer.h"
#include "session.h"

void tui_init(void);
void tui_cleanup(void);
void tui_render(Timer *timer, Session *session);
int tui_get_input(void);

#endif
