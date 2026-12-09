#ifndef Tester_h
#define Tester_h

#include <string>
#include <vector>

struct TestCase
{
    std::string command;
    std::string expectedOutput;
    bool expectError = false;
    bool hasConsoleInput = false;
    std::string consoleInput;
    std::string checkFile; // If non-empty, verify contents of this file instead of stdout
};

class Tester
{
public:
    Tester();
    bool Test();

private:
    void setTests();
    void cleanupFiles() const;
    bool runOneTest(const TestCase& tc, std::string& failureDetails);

    std::vector<std::string> filesToDelete;
    std::vector<TestCase> tests;
};

#endif // Tester_h