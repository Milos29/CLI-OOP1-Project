#include "Tokenizer.h"
#include "MyException.h"
#include "Utility.h"
#include "Command.h"


#include <vector>


Tokenizer::TokenType operator&(Tokenizer::TokenType a, Tokenizer::TokenType b)
{
    return (Tokenizer::TokenType)((int)a & (int)b);
}

Tokenizer::TokenType operator|(Tokenizer::TokenType a, Tokenizer::TokenType b)
{
    return (Tokenizer::TokenType)((int)a | (int)b);
}

// Splits string if it encounters delimiters(' ' or '\t')
std::vector<std::vector<std::string>> Tokenizer::tokenize(const std::string& input)
{
    std::vector<std::string> pipes = extractPipeSegments(input);
    std::vector<std::vector<std::string>> tokens(pipes.size());
    int subStringLength;
    for (int i = 0; i < tokens.size(); i++)
    {
        char lastC = 'A';
        bool isLiteral = false;
        int startIndex = 0, endIndex = 0;
        int lessThanCount = 0, greaterThanCount = 0;
        pipes[i] += " ";
        for (char c : pipes[i])
        {
            endIndex++;
            if (c == '\"')
            {
                isLiteral = !isLiteral;
            }
            else if (!isLiteral && (std::isspace(c) || c == '<' || c == '>'))
            {
                subStringLength = endIndex - startIndex - 1;
                if (subStringLength > 0)
                {
                    std::string t = "";
                    std::string& lastToken = (tokens[i].size() ? tokens[i][tokens[i].size() - 1] : t);
                    if (lastToken == "<" || lastToken == ">" || lastToken == ">>")
                        lastToken += pipes[i].substr(startIndex, subStringLength);
                    else
                        tokens[i].push_back(pipes[i].substr(startIndex, subStringLength));
                }
                startIndex = endIndex;
                if (c == '<')
                {
                    if(lessThanCount)
                        throw IStreamRedirectionException();
                    
                    lessThanCount++;
                    startIndex--;
                }
                else if (c == '>')
                {
                    if (greaterThanCount > 1 || (greaterThanCount == 1 && lastC != '>'))
                        throw OStreamRedirectionException();
                    
                    greaterThanCount++;
                    startIndex--;
                }
                
            }
            lastC = c;
        }
        if (isLiteral)
            throw IncompleteQuotationException();
    }
    return tokens;
}

Tokenizer::TokenType Tokenizer::tokenType(const std::string& s)
{
    if (s.size() == 0)
        return TokenType::EmptyStr;

    if (s[0] == '"')
        return TokenType::Literal;

    if (s[0] == '<' && s.size() > 1)
        return TokenType::IStream;

    if (s[0] == '>' && s.size() > 1)
        return TokenType::OStream;

    if (s[0] == '-' && s.size() > 1)
        return TokenType::Parameter;
    
    return TokenType::Str;
}

std::vector<Tokenizer::TokenType> Tokenizer::tokenTypes(const std::vector<std::string>& v)
{
    std::vector<Tokenizer::TokenType>tokenTypes(v.size());
    
    for (int i = 0; i < v.size(); i++)
        tokenTypes[i] = tokenType(v[i]);

    return tokenTypes;
}

// Finds out if given string can be equal to vector of token types
bool Tokenizer::equals(const std::vector<Tokenizer::TokenType>& v, const std::string& s)
{
    if (!isTokenTypeVector(s)||numberOfTokens(s)!=v.size())
        return false;
  
    int index = 0;
    Tokenizer::TokenType t;

    for (int i = 0; i < v.size(); i++)
    {
        if (index >= s.size())
            return false;

        if (s[index] == '[')
        {
            int j = s.find(']', index);
            if (j == -1)
                return false;

            t = TokenType::NotAToken;

            for (int k = i + 1; k < j; k++)
                t = t | convert(s[k]);

            if ((t & v[i]) == TokenType::NotAToken)
                return false;

            index = j;
        }
        else
        {
            if (v[i] != convert(s[index]))
                return false;
        }
      
        index++;
    }

    return true;
}

int Tokenizer::equalsTo(const std::vector<Tokenizer::TokenType>& vt, const std::vector<std::string>& vs)
{
    for (int i = 0; i < vs.size(); i++)
    {
        if (equals(vt, vs[i]))
            return i;
    }

    return -1;
}

bool Tokenizer::equals(const std::vector<Tokenizer::TokenType>& vt, const std::vector<std::string>& vs)
{
    return equalsTo(vt, vs) != -1;
}

int Tokenizer::indexOfTokenType(const std::vector<Tokenizer::TokenType>& v, Tokenizer::TokenType t)
{
    for (int i = 0; i < v.size(); i++)
    {
        if (v[i] == t)
            return i;
    }

    return -1;
}

bool Tokenizer::hasTokenType(const std::vector<Tokenizer::TokenType>& v, Tokenizer::TokenType t)
{
    return indexOfTokenType(v, t) != -1;
}

int Tokenizer::numberOfTok(const std::string& s)
{
    if (!isTokenTypeVector(s))
        return -1;

    return numberOfTokens(s);
}

// Finds out if given string can be compared to a vector of token types
bool Tokenizer::isTokenTypeVector(const std::string& s)
{
    if (s.size() == 0 || s[0] == ']')
        return false;

    bool openBracket = false;
    std::vector<char> characters = { 's','e','i','o','l','p','[',']' };

    for (int i = 0; i < s.size(); i++)
    {
        if (!Utility::isCharacter(s[i], characters))
            return false;

        if (s[i] == '[')
        {
            if (openBracket)
                return false;

            openBracket = true;
        }
        else if (s[i] == ']')
        {
            if (s[i - 1] == '[')
                return false;

            if (!openBracket)
                return false;

            openBracket = false;
        }
    }

    return !openBracket;
}

Tokenizer::TokenType Tokenizer::convert(char c)
{
    if (c == 's')
        return TokenType::Str;

    if (c == 'l')
        return TokenType::Literal;

    if (c == 'i')
        return TokenType::IStream;

    if (c == 'o')
        return TokenType::OStream;

    if (c == 'e')
        return TokenType::EmptyStr;

    if (c == 'p')
        return TokenType::Parameter;

    return TokenType::NotAToken;
}

// Assumes s is tokenType vector
int Tokenizer::numberOfTokens(const std::string& s)
{
    int n = 0;
    bool isBracketOpen = false;

    for (int i = 0; i < s.size(); i++)
    {
        if (s[i] == '[')
        {
            n++;
            isBracketOpen = true;
        }

        else if (s[i] == ']')
        {
            isBracketOpen = false;
        }

        else if (!isBracketOpen)
        {
            n++;
        } 
    }

    return n;
}

// splits string if it encounters delimiter '|'
std::vector<std::string> Tokenizer::extractPipeSegments(std::string input)
{
    input += "|";

    std::vector<std::string> pipes;
    bool isLiteral = false;
    int startIndex = 0, endIndex = 0, subStringLength;

    for (char c : input)
    {
        endIndex++;

        if (c == '\"')
        {
            isLiteral = !isLiteral;
        }

        else if (!isLiteral && c == '|')
        {
            subStringLength = endIndex - startIndex - 1;
            pipes.push_back(input.substr(startIndex, subStringLength));
            startIndex = endIndex;
        }
    }

    if (isLiteral)
        throw IncompleteQuotationException();

    return pipes;
}

typedef std::vector<std::string> vecStr;

std::vector<std::vector<Tokenizer::TokenType>> Tokenizer::checkSyntax(const std::vector<std::vector<std::string>>& tokens)
{
    if (tokens.size() == 0)
        throw NoInputException();

    std::vector<std::vector<Tokenizer::TokenType>> vvt(tokens.size());

    for (int i = 0; i < tokens.size(); i++)
    {
        if (tokens[i].size() == 0)
            throw NoInputException();

        const std::string& cmd = tokens[i][0];

        Command::CommandPipePosition cmdPipePosition = Command::commandPipePosition(cmd);

        if (cmdPipePosition == Command::CommandPipePosition::None)
            throw NoCommandException(cmd);

        if (cmdPipePosition == Command::CommandPipePosition::Only && tokens.size() != 1)
            throw CommandPipePositionException();

        if (cmdPipePosition == Command::CommandPipePosition::First && i != 0)
            throw CommandPipePositionException();

        if (cmdPipePosition == Command::CommandPipePosition::Last && i != tokens.size() - 1)
            throw CommandPipePositionException();

        std::vector<Tokenizer::TokenType>v = Tokenizer::tokenTypes(tokens[i]);
        vvt[i] = v;

        if (i != 0 && Tokenizer::hasTokenType(v, Tokenizer::TokenType::IStream))
            throw IStreamRedirectionException();

        if (i != tokens.size() - 1 && Tokenizer::hasTokenType(v, Tokenizer::TokenType::OStream))
            throw OStreamRedirectionException();


        if (cmd == "cls")
        {
            if (!Tokenizer::equals(v, vecStr{ "s" }))
                throw InvalidArgumentException();
        }

        else if (cmd == "date" || cmd == "time")
        {
            if (!Tokenizer::equals(v, vecStr{ "s", "so" }))
                throw InvalidArgumentException();
        }

        else if (cmd == "prompt")
        {
            if (!Tokenizer::equals(v, vecStr{ "sl" }))
                throw InvalidArgumentException();
        }

        else if (cmd == "touch" || cmd == "truncate" || cmd == "rm")
        {
            if (!Tokenizer::equals(v, vecStr{ "ss" }))
                throw InvalidArgumentException();
        }

        else if (cmd == "echo")
        {
            if ((i == 0 && !Tokenizer::equals(v, vecStr{ "s", "s[lsio]","s[ls]o","s[io][io]" })) ||
                (i != 0 && !Tokenizer::equals(v, vecStr{ "s", "so" })))
                throw InvalidArgumentException();
        }

        else if (cmd == "batch")
        {
            if ((i == 0 && !Tokenizer::equals(v, vecStr{ "s", "s[lsio]","s[ls]o","s[io][io]" })) ||
                (i != 0 && !Tokenizer::equals(v, vecStr{ "s", "so" })))
                throw InvalidArgumentException();
        }

        else if (cmd == "wc" || cmd == "head")
        {
            if ((i == 0 && !Tokenizer::equals(v, vecStr{ "sp","sp[lsio]","sp[ls]o","sp[io][io]" })) ||
                (i != 0 && !Tokenizer::equals(v, vecStr{ "sp","spo" })))
                throw InvalidArgumentException();
        }

        else if (cmd == "tr")
        {
            if ((i == 0 && !Tokenizer::equals(v, vecStr{ "sl","s[ls]l","sl[io]","s[ls]l[lo]","slli","sl[io][io]","s[sl]llo","sll[io][io]" })) ||
                (i != 0 && !Tokenizer::equals(v, vecStr{ "sl","sl[lo]","sllo" })))
                throw InvalidArgumentException();
        }
    }

    return vvt;
}
