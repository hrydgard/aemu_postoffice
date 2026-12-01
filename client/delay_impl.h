#ifndef __DELAY_IMPL_H
#define __DELAY_IMPL_H

#ifdef __cplusplus
extern "C" {
#endif

void delay(int ms);
// Monotonic seconds (network test simulator timing).
double delay_now_seconds(void);

#ifdef __cplusplus
}
#endif

#endif
