#include "App.h"
	#ifdef _WIN32
#include <Windows.h>

#endif


int main() {
#ifdef _WIN32
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);
#endif
	
	App app;
	app.run();
	return 0;
}
