#ifndef Tokenizer_h
#define Tokenizer_h


#include<iostream>
#include <string>
#include <vector>


class Tokenizer
{
public:
    enum class TokenType
    {
        NotAToken = 0, Str = 1 << 0, Literal = 1 << 1, IStream = 1 << 2,
        OStream = 1 << 3, EmptyStr = 1 << 4, Parameter = 1 << 5
    };
    friend Tokenizer::TokenType operator&(Tokenizer::TokenType a, Tokenizer::TokenType b);
    friend Tokenizer::TokenType operator|(Tokenizer::TokenType a, Tokenizer::TokenType b);

    static std::vector<std::vector<std::string>> tokenize(const std::string& input);
    static Tokenizer::TokenType tokenType(const std::string& s);
    static std::vector<Tokenizer::TokenType> tokenTypes(const std::vector<std::string>& v);
    static bool equals(const std::vector<Tokenizer::TokenType>& v, const std::string& s);
    static int equalsTo(const std::vector<Tokenizer::TokenType>& vt, const std::vector<std::string>& vs);
    static bool equals(const std::vector<Tokenizer::TokenType>& vt, const std::vector<std::string>& vs);
    static int indexOfTokenType(const std::vector<Tokenizer::TokenType>& v, Tokenizer::TokenType t);
    static bool hasTokenType(const std::vector<Tokenizer::TokenType>& v, Tokenizer::TokenType t);
    static int numberOfTok(const std::string& s);
    static std::vector<std::vector<Tokenizer::TokenType>> checkSyntax(const std::vector<std::vector<std::string>>& tokens);

private:
    static bool isTokenTypeVector(const std::string& s);
    static Tokenizer::TokenType convert(const char c);
    static int numberOfTokens(const std::string& s);

    static std::vector<std::string> extractPipeSegments(std::string input);
};


#endif // Tokenizer_h
