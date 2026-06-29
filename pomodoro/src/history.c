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
