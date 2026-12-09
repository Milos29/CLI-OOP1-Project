#ifndef Tokenizer_h
#define Tokenizer_h

#include <string>
#include <vector>

struct Token
{
    enum class Type
    {
        Word,
        Literal,
        IStream,
        OStream,
        Parameter
    };

    Type type;
    std::string value;
    bool append = false;
};

class Tokenizer
{
public:
    static std::vector<std::vector<Token>> tokenize(const std::string& input);

private:
    static std::vector<std::string> extractPipeSegments(const std::string& input);
    static std::vector<Token> tokenizeSegment(const std::string& segment);
};

#endif // Tokenizer_h