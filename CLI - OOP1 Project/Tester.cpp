#include "Tester.h"
#include "CLI.h"

std::string Tester::exceptionInfo = "";

bool Tester::hadException = false;

Tester::Tester() {
    setTests();
}

void Tester::setExceptionInfo(const char* s) {
    exceptionInfo = std::string(s);
    hadException = true;
}

void Tester::setTests() {
    std::string paragraph1 = "A C++ program is a sequence of text files (typically header and source files) that contain declarations. They undergo translation to become an executable program, which is executed when the C++ implementation calls its main function.";
    Utility::setFileText("input.txt", paragraph1);
    filesToDelete = { "output.txt","test1.txt","test2.txt","empty.txt","batch.txt","empty.txt" };

    tests = std::vector<std::vector<std::string>>
    {
        {"echo \"Hello World!\"","Hello World!"},
        {"echo input.txt","A C++ program is a sequence of text files (typically header and source files) that contain declarations. They undergo translation to become an executable program, which is executed when the C++ implementation calls its main function."},
        {"wc -w input.txt","36"},
        {"wc -c \"Hello World!\"","12"},
        {"a","","exception"},
        {"touch output.txt",""},
        {"touch output.txt","","exception"},
        {"echo","AAA","console","AAA"},
        {"wc -w","5","console","Hello World!\nHow are you?"},
        {"echo","Hello World!\nHow are you?","console","Hello World!\nHow are you?"},
        {"echo \"This is a test\" | tr \"test\" \"sample\"","This is a sample"},
        {"head -n2","First line of input\nSecond line of input","console","First line of input\nSecond line of input\nThird line of input"},
        {"echo \"a\" | tr \"a\" \"echo input.txt | wc -c > input.txt\" >input.txt","echo input.txt | wc -c > input.txt"},
        {"batch input.txt",""},
        {"echo input.txt","34"},
        {"echo >input.txt",paragraph1,"console",paragraph1},
        {"echo \"Hello World!\"", "Hello World!"},
        {"echo input.txt", "A C++ program is a sequence of text files (typically header and source files) that contain declarations. They undergo translation to become an executable program, which is executed when the C++ implementation calls its main function."},
        {"prompt \"$>\"", ""},
        {"echo \"Test\"", "Test"},
        {"touch test1.txt", ""},
        {"echo \"Test content\" > test1.txt", ""},
        {"echo test1.txt", "Test content"},
        {"truncate test1.txt", ""},
        {"echo test1.txt", ""},
        {"rm test1.txt", ""},
        {"rm nonexistent.txt", "", "exception"},
        {"wc -w input.txt", "36"},
        {"wc -c \"Hello World!\"", "12"},
        {"wc -w \"\"", "0"},
        {"wc -c \"\"", "0"},
        {"wc -w \"   \"", "0"},
        {"wc -x input.txt", "", "exception"},
        {"echo > test2.txt","", "console", "Line 1\nLine 2"},
        {"echo test2.txt", "Line 1\nLine 2"},
        {"echo \"More content\" >> test2.txt", ""},
        {"echo test2.txt", "Line 1\nLine 2More content"},
        {"echo", "AAA", "console", "AAA"},
        {"wc -w", "5", "console", "Hello World!\nHow are you?"},
        {"echo", "Hello World!\nHow are you?", "console", "Hello World!\nHow are you?"},
        {"echo \"This is a test\" | tr \"test\" \"sample\"", "This is a sample"},
        {"echo \"Hello\" | tr \"l\" \"L\" | tr \"H\" \"h\"", "heLLo"},
        {"echo \"counting words\" | wc -w", "2"},
        {"echo \"test\" | tr \"t\" \"T\" > test2.txt", ""},
        {"head -n2", "First line of input\nSecond line of input", "console", "First line of input\nSecond line of input\nThird line of input"},
        {"head -n0", "", "console", "Some text"},
        {"head -n1 input.txt", paragraph1},
        {"head -nx input.txt", "", "exception"},
        {"tr \"This is the test\" \"test\" \"best\"", "This is the best" },
        {"tr \"THIS IS a TEST\" \"a\" \"A\"", "THIS IS A TEST" },
        {"tr \"a\" \"\" \"replacement\"", "", "exception"},
        {"echo \"a\" | tr \"a\" \"echo input.txt | wc -c > input.txt\" >input.txt", "echo input.txt | wc -c > input.txt"},
        {"batch input.txt", ""},
        {"echo input.txt", "34"},
        {"invalidcommand", "", "exception"},
        {"echo \"unclosed quote", "", "exception"},
        {"tr", "", "exception"},
        {"wc", "", "exception"},
        {"head", "", "exception"},
        {"head -n", "", "exception"},
        {"echo > >", "", "exception"},
        {"echo < <", "", "exception"},
        {"echo \"Hello World\" | tr \"World\" \"Universe\" | tr \"Universe\" \"Galaxy\"", "Hello Galaxy"},
        {"echo \"test test test\" | tr \"test\" \"check\" | wc -w", "3"},
        {"echo | head -n2 | wc -w", "2","console","Line1\nLine2\nLine3"},
        {"echo \"count these words\" | tr \"count\" \"COUNT\" | wc -w", "3"},
        {"touch test1.txt", ""},
        {"echo > test1.txt", "","console","Line 1\nLine 2\nLine 3"},
        {"head -n2 test1.txt", "Line 1\nLine 2"},
        {"wc -w test1.txt", "6"},
        {"echo \"Additional line\" >> test1.txt", ""},
        {"wc -w test1.txt", "7"},
        {"truncate test1.txt", ""},
        {"wc -w test1.txt", "0"},
        {"tr", "", "exception"},
        {"head -n", "", "exception"},
        {"head -nx", "", "exception"},
        {"head -n-1", "", "exception"},
        {"wc -w -c", "", "exception"},
        {"wc -x", "", "exception"},
        {"echo >", "", "exception"},
        {"echo >>", "", "exception"},
        {"echo | |", "", "exception"},
        {"touch", "", "exception"},
        {"rm", "", "exception"},
        {"echo \"\"", ""},
        {"echo \" \"", " "},
        {"wc -w \"   \"", "0"},
        {"wc -c \"\"", "0"},
        {"head -n0", "", "console", "Some text"},
        {"head -n1", "", "console", ""},
        {"tr \"aaa\" \"a\"", ""},
        {"tr \"a\" \"aaa\"", "a"},
        {"echo \"test\" > test1.txt > test2.txt", "", "exception"},
        {"echo \"test\" < test1.txt < test2.txt", "", "exception"},
        {"echo \"test\" > test1.txt | wc -w", "", "exception"},
        {"echo \"invalid command\" > batch.txt", ""},
        {"batch batch.txt", "", "exception"},
        {"echo", "Multiple\nLine\nInput\nTest", "console", "Multiple\nLine\nInput\nTest"},
        {"echo \"!@#$%^&*()\"", "!@#$%^&*()"},
        {"echo \"Tab\tTest\"", "Tab\tTest"},
        {"wc -w \"Tab\tTest\"", "2"},
        {"touch empty.txt", ""},
        {"wc -w empty.txt", "0"},
        {"wc -c empty.txt", "0"},
        {"head -n5 empty.txt", ""},
        {"echo empty.txt", ""},
        {"echo", "Special\tCharacters\nTest", "console", "Special\tCharacters\nTest"},
        {"wc -w", "3", "console", "Special\tCharacters\nTest"},
    };
}

void Tester::runOneTest(std::vector<std::string>& t) {
    hadException = false;
    std::string test = t[0], answer = t[1], mode = t.size() > 2 ? t[2] : "", arg1 = t.size() > 3 ? t[3] : "";

    int index = test.rfind('>');
    std::ofstream f(outputFileName);

    if (mode == "console")
        Utility::setFileText(inputFileName, arg1);

    std::ifstream r(inputFileName);
    std::streambuf* coutbuf = std::cout.rdbuf(), * cinbuf = std::cin.rdbuf();

    std::cout.rdbuf(f.rdbuf());
    std::cin.rdbuf(r.rdbuf());

    CLI::getInstance().runOneCommand(test);

    f.close();
    if (hadException)
        index = -1;

    std::cout.rdbuf(coutbuf);
    std::cin.rdbuf(cinbuf);

    std::string output = Utility::getFileText(index == -1 ? outputFileName : test.substr(index + 1));

    if (output.size() && output[output.size() - 1] == '\n')
        output.replace(output.size() - 1, 1, "");

    if (mode == "exception") {
        if (output == exceptionInfo)
            testsPassed++;
        else
            t[0] = "BAD test" + output + "\n" + exceptionInfo;
        return;
    }

    if (hadException) {
        t[0] = "Test error: " + exceptionInfo;
        return;
    }

    if (mode == "console") {
        t[0] = Utility::replace(t[0] + "\n" + arg1 + "\n^Z", "\n", "\\n ");
    }

    if (output == answer)
        testsPassed++;
    else
        t[0] += "\n\t\t\tgot: " + output + "\n\t\t\twanted: " + answer;
}

void Tester::Test() {
    Utility::deleteFiles(filesToDelete);
    int index = 1, n = tests.size();
    int numberOfDigits = std::ceil(log10(n + 0.2f));

    for (auto& test : tests) {
        int t = testsPassed;
        runOneTest(test);
        bool testPassed = t != testsPassed;

        std::cout << (testPassed ? '+' : '-') << "  Test " <<
            std::string(numberOfDigits - std::ceil(log10(index + 1)), ' ')
            << "#" << index << ": " << "[ " << test[0].substr(0, testPassed ? 120 : test[0].size()) << " ] ";

        index++;
        std::cout << '\n';
    }

    std::cout << std::setprecision(4) << "\n\n" << testsPassed << "/" << n << " ("
        << 100.0f * testsPassed / (n == 0 ? 1 : n) << "%)" << " tests passed\n\n\n\n\n\n";
}


