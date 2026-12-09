#ifndef Tester_h
#define Tester_h


#include "Utility.h"


#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>
#include <iomanip>


class Tester
{
public:
    Tester();
    static void setExceptionInfo(const char* s);
    void Test();

private:
    void setTests();
    void runOneTest(std::vector<std::string>& t);

    static std::string exceptionInfo;
    static bool hadException;

    std::vector<std::string>filesToDelete;
    std::vector<std::vector<std::string>>tests;
    int testsPassed = 0;
    std::string inputFileName = "./../console.txt";
    std::string outputFileName = "./../tester.txt";
};


#endif // Tester_h