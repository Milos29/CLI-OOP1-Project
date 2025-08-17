#include "CLI.h"
#include "Tester.h"


int main()
{
	//Tester t{};
	//t.Test();
	CLI::getInstance().run();
}
//echo < commands.txt | head -n3 | tr "time" "date" | batch