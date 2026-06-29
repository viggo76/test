#ifndef HISTORY_H
#define HISTORY_H

typedef struct {
    char filepath[256];
} History;

void history_init(History *h, const char *filepath);
void history_record(History *h, const char *type, int duration, int completed);
int history_list(History *h, int count, char *buffer, int bufsize);

#endif
