#include <thread>
#include <chrono>

extern "C" {

void delay(int ms){
	auto duration = std::chrono::milliseconds(ms);
	std::this_thread::sleep_for(duration);
}

double delay_now_seconds(void){
	return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

}
