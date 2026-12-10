#ifndef Parser_h
#define Parser_h

#include "Tokenizer.h"

#include <string>
#include <vector>

struct ParsedCommand
{
    std::string name;
    std::vector<Token> args;
    std::string inputFile;
    std::string outputFile;
    bool appendOutput = false;

    bool hasInputRedirection() const { return !inputFile.empty(); }
    bool hasOutputRedirection() const { return !outputFile.empty(); }
};

class Parser
{
public:
    static std::vector<ParsedCommand> parse(const std::string& line);
};

#endif // Parser_h