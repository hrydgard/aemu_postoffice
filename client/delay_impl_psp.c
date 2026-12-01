#include <pspthreadman.h>

double delay_now_seconds(void){
	return (double)sceKernelGetSystemTimeWide() / 1000000.0;
}

void delay(int ms){
	sceKernelDelayThread(ms * 1000);
}
