#include "Tokenizer.h"
#include "MyException.h"

#include <cctype>

std::vector<std::vector<Token>> Tokenizer::tokenize(const std::string& input) {
    std::vector<std::string> segments = extractPipeSegments(input);
    std::vector<std::vector<Token>> result;
    result.reserve(segments.size());

    for (const std::string& segment : segments)
        result.push_back(tokenizeSegment(segment));

    return result;
}

std::vector<std::string> Tokenizer::extractPipeSegments(const std::string& input) {
    std::vector<std::string> segments;
    bool inQuotes = false;
    size_t start = 0;

    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == '\"') {
            inQuotes = !inQuotes;
        }
        else if (!inQuotes && input[i] == '|') {
            segments.push_back(input.substr(start, i - start));
            start = i + 1;
        }
    }

    if (inQuotes)
        throw IncompleteQuotationException();

    segments.push_back(input.substr(start));
    return segments;
}

std::vector<Token> Tokenizer::tokenizeSegment(const std::string& segment) {
    std::vector<Token> tokens;
    bool hasInputRedirection = false;
    bool hasOutputRedirection = false;
    size_t i = 0;
    const size_t n = segment.size();

    auto skipSpaces = [&]() {
        while (i < n && std::isspace(static_cast<unsigned char>(segment[i])))
            i++;
        };

    auto readTarget = [&]() -> std::string {
        skipSpaces();
        size_t start = i;
        while (i < n && !std::isspace(static_cast<unsigned char>(segment[i])) &&
            segment[i] != '<' && segment[i] != '>') {
            i++;
        }
        return segment.substr(start, i - start);
        };

    while (true) {
        skipSpaces();
        if (i >= n)
            break;

        if (segment[i] == '<') {
            if (hasInputRedirection)
                throw IStreamRedirectionException();

            hasInputRedirection = true;
            i++;
            std::string target = readTarget();
            if (target.empty())
                throw IStreamRedirectionException();

            tokens.push_back({ Token::Type::IStream, target, false });
        }
        else if (segment[i] == '>') {
            if (hasOutputRedirection)
                throw OStreamRedirectionException();

            hasOutputRedirection = true;
            i++;
            bool append = false;
            if (i < n && segment[i] == '>') {
                append = true;
                i++;
            }

            std::string target = readTarget();
            if (target.empty())
                throw OStreamRedirectionException();

            tokens.push_back({ Token::Type::OStream, target, append });
        }
        else if (segment[i] == '\"') {
            i++;
            size_t start = i;
            while (i < n && segment[i] != '\"')
                i++;

            if (i >= n)
                throw IncompleteQuotationException();

            tokens.push_back({ Token::Type::Literal, segment.substr(start, i - start), false });
            i++;
        }
        else {
            size_t start = i;
            bool inQuotes = false;
            while (i < n) {
                if (segment[i] == '\"')
                    inQuotes = !inQuotes;
                else if (!inQuotes && (std::isspace(static_cast<unsigned char>(segment[i])) ||
                    segment[i] == '<' || segment[i] == '>'))
                    break;
                i++;
            }

            if (inQuotes)
                throw IncompleteQuotationException();

            std::string word = segment.substr(start, i - start);
            Token::Type type = (word.size() > 1 && word[0] == '-')
                ? Token::Type::Parameter
                : Token::Type::Word;
            tokens.push_back({ type, word, false });
        }
    }

    return tokens;
}