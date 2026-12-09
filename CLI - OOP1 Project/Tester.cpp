#include "Tester.h"
#include "CLI.h"
#include "Utility.h"

#include <iomanip>
#include <iostream>
#include <sstream>

Tester::Tester() {
    setTests();
}

void Tester::cleanupFiles() const {
    Utility::deleteFiles(filesToDelete);
}

void Tester::setTests() {
    const std::string paragraph1 =
        "A C++ program is a sequence of text files (typically header and source files) "
        "that contain declarations. They undergo translation to become an executable "
        "program, which is executed when the C++ implementation calls its main function.";

    filesToDelete = { "input.txt", "output.txt", "test1.txt", "test2.txt", "empty.txt", "batch.txt" };
    cleanupFiles();
    Utility::setFileText("input.txt", paragraph1);

    tests = {
        // Basic echo, wc, touch, truncate, rm, prompt
        { "echo \"Hello World!\"", "Hello World!" },
        { "echo input.txt", paragraph1 },
        { "wc -w input.txt", "36" },
        { "wc -c \"Hello World!\"", "12" },
        { "a", "", true },
        { "touch output.txt", "" },
        { "touch output.txt", "", true },
        { "prompt \"$>\"", "" },
        { "echo \"Test\"", "Test" },
        { "touch test1.txt", "" },
        { "echo \"Test content\" > test1.txt", "" },
        { "echo test1.txt", "Test content" },
        { "truncate test1.txt", "" },
        { "echo test1.txt", "" },
        { "rm test1.txt", "" },
        { "rm nonexistent.txt", "", true },

        // Console input
        { "echo", "AAA", false, true, "AAA" },
        { "wc -w", "5", false, true, "Hello World!\nHow are you?" },
        { "echo", "Hello World!\nHow are you?", false, true, "Hello World!\nHow are you?" },
        { "echo", "Multiple\nLine\nInput\nTest", false, true, "Multiple\nLine\nInput\nTest" },
        { "echo", "Special\tCharacters\nTest", false, true, "Special\tCharacters\nTest" },
        { "wc -w", "3", false, true, "Special\tCharacters\nTest" },

        // Quotes, whitespace, special chars, empty files
        { "echo \"\"", "" },
        { "echo \" \"", " " },
        { "echo \"!@#$%^&*()\"", "!@#$%^&*()" },
        { "echo \"Tab\tTest\"", "Tab\tTest" },
        { "wc -w \"Tab\tTest\"", "2" },
        { "wc -w \"\"", "0" },
        { "wc -c \"\"", "0" },
        { "wc -w \"   \"", "0" },
        { "touch empty.txt", "" },
        { "wc -w empty.txt", "0" },
        { "wc -c empty.txt", "0" },
        { "head -n5 empty.txt", "" },
        { "echo empty.txt", "" },

        // Redirection (> and >>)
        { "echo > test2.txt", "Line 1\nLine 2", false, true, "Line 1\nLine 2", "test2.txt" },
        { "echo test2.txt", "Line 1\nLine 2" },
        { "echo \"More content\" >> test2.txt", "" },
        { "echo test2.txt", "Line 1\nLine 2More content" },
        { "echo \"test\" | tr \"t\" \"T\" > test2.txt", "" },
        { "echo test2.txt", "TesT" },

        // Pipes & text commands (tr, head, wc)
        { "echo \"This is a test\" | tr \"test\" \"sample\"", "This is a sample" },
        { "echo \"Hello\" | tr \"l\" \"L\" | tr \"H\" \"h\"", "heLLo" },
        { "echo \"counting words\" | wc -w", "2" },
        { "echo \"Hello World\" | tr \"World\" \"Universe\" | tr \"Universe\" \"Galaxy\"", "Hello Galaxy" },
        { "echo \"test test test\" | tr \"test\" \"check\" | wc -w", "3" },
        { "echo | head -n2 | wc -w", "2", false, true, "Line1\nLine2\nLine3" },
        { "echo \"count these words\" | tr \"count\" \"COUNT\" | wc -w", "3" },
        { "head -n2", "First line of input\nSecond line of input", false, true, "First line of input\nSecond line of input\nThird line of input" },
        { "head -n0", "", false, true, "Some text" },
        { "head -n1", "", false, true, "" },
        { "head -n1 input.txt", paragraph1 },
        { "tr \"This is the test\" \"test\" \"best\"", "This is the best" },
        { "tr \"THIS IS a TEST\" \"a\" \"A\"", "THIS IS A TEST" },
        { "tr \"aaa\" \"a\"", "" },
        { "tr \"a\" \"aaa\"", "a" },

        // File manipulation sequence
        { "touch test1.txt", "" },
        { "echo > test1.txt", "", false, true, "Line 1\nLine 2\nLine 3" },
        { "head -n2 test1.txt", "Line 1\nLine 2" },
        { "wc -w test1.txt", "6" },
        { "echo \"Additional line\" >> test1.txt", "" },
        { "wc -w test1.txt", "7" },
        { "truncate test1.txt", "" },
        { "wc -w test1.txt", "0" },

        // Batch & complex redirection
        { "echo \"a\" | tr \"a\" \"echo input.txt | wc -c > input.txt\" >input.txt", "echo input.txt | wc -c > input.txt", false, false, "", "input.txt" },
        { "batch input.txt", "" },
        { "echo input.txt", "34" },
        { "echo >input.txt", paragraph1, false, true, paragraph1, "input.txt" },

        // Regression tests for recently fixed bugs (tr < file, batch > / |, trailing >)
        { "echo \"apple\" > test2.txt", "" },
        { "tr \"a\" \"A\" < test2.txt", "Apple" },
        { "echo \"badcmd\" > batch.txt", "" },
        { "echo \"echo ok\" >> batch.txt", "" },
        { "batch batch.txt > test1.txt", "badcmd is not recognized as an internal or external command.", false, false, "", "test1.txt" },
        { "batch batch.txt | wc -w", "10" },
        { "echo \"invalid command\" > batch.txt", "" },
        { "batch batch.txt", "", true },

        // Error cases
        { "invalidcommand", "", true },
        { "echo \"unclosed quote", "", true },
        { "tr", "", true },
        { "tr \"a\" \"\" \"replacement\"", "", true },
        { "wc", "", true },
        { "wc -x input.txt", "", true },
        { "wc -w -c", "", true },
        { "wc -x", "", true },
        { "head", "", true },
        { "head -n", "", true },
        { "head -nx input.txt", "", true },
        { "head -n-1", "", true },
        { "echo > >", "", true },
        { "echo < <", "", true },
        { "echo >", "", true },
        { "echo >>", "", true },
        { "touch >", "", true },
        { "echo | |", "", true },
        { "touch", "", true },
        { "rm", "", true },
        { "echo \"test\" > test1.txt > test2.txt", "", true },
        { "echo \"test\" < test1.txt < test2.txt", "", true },
        { "echo \"test\" > test1.txt | wc -w", "", true },
    };
}

bool Tester::runOneTest(const TestCase& tc, std::string& failureDetails) {
    std::istringstream inStream(tc.hasConsoleInput ? tc.consoleInput : "");
    std::ostringstream outStream;

    std::streambuf* oldCin = std::cin.rdbuf(inStream.rdbuf());
    std::streambuf* oldCout = std::cout.rdbuf(outStream.rdbuf());

    CLI::getInstance().runOneCommand(tc.command);

    std::cin.rdbuf(oldCin);
    std::cout.rdbuf(oldCout);
    std::cin.clear();

    std::string output = tc.checkFile.empty()
        ? outStream.str()
        : Utility::getFileText(tc.checkFile);

    if (!output.empty() && output.back() == '\n')
        output.pop_back();

    if (tc.expectError) {
        if (!output.empty())
            return true;

        failureDetails = "expected an error, got empty output";
        return false;
    }

    if (output == tc.expectedOutput)
        return true;

    failureDetails = "\n\t\t\tgot: " + output + "\n\t\t\twanted: " + tc.expectedOutput;
    return false;
}

bool Tester::Test() {
    const int total = static_cast<int>(tests.size());
    int passed = 0;

    int width = 1;
    for (int n = total; n >= 10; n /= 10)
        width++;

    for (int i = 0; i < total; i++) {
        std::string failureDetails;
        bool ok = runOneTest(tests[i], failureDetails);
        if (ok)
            passed++;

        std::string label = tests[i].command;
        if (tests[i].hasConsoleInput)
            label = Utility::replace(label + "\\n " + tests[i].consoleInput + "\\n ^Z", "\n", "\\n ");
        if (ok && label.size() > 120)
            label = label.substr(0, 120);

        std::cout << (ok ? '+' : '-') << "  Test #"
            << std::setw(width) << (i + 1) << ": [ " << label << " ]";
        if (!ok)
            std::cout << " " << failureDetails;
        std::cout << '\n';
    }

    cleanupFiles();
    CLI::getInstance().setReadyPrompt("$");

    std::cout << std::setprecision(4) << "\n\n" << passed << "/" << total << " ("
        << 100.0f * passed / (total == 0 ? 1 : total) << "%) tests passed\n\n";

    return passed == total;
}