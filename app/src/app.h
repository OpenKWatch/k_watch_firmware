#ifndef APP_H
#define APP_H

#include "event.h"

#ifdef __cplusplus
extern "C" {
#endif

int app_init(void);
uint32_t app_task_handler(void);

struct screen;
void app_switch_screen(struct screen* screen);

#ifdef __cplusplus
}
#endif

#endif /* APP_H */
