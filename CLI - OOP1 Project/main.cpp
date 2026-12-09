#include "CLI.h"
#include "Tester.h"

#include <string>

int main(int argc, char* argv[]) {
	if (argc > 1 && std::string(argv[1]) == "--test") {
		Tester tester;
		tester.Test();
	}

	CLI::getInstance().run();
	return 0;
}