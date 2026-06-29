#include "tui.h"

void tui_init(void) {}
void tui_cleanup(void) {}
void tui_render(Timer *timer, Session *session) { (void)timer; (void)session; }
int tui_get_input(void) { return -1; }
