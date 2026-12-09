#ifndef Reader_h
#define Reader_h

#include "Parser.h"

#include <memory>
#include <string>

class Reader
{
public:
    virtual ~Reader() = default;
    static std::unique_ptr<Reader> createFromParsed(const ParsedCommand& cmd, size_t argIndex = 0);
    virtual std::string readInput() const = 0;

protected:
    Reader() = default;
};

class FileReader : public Reader
{
public:
    explicit FileReader(std::string fileName);
    std::string readInput() const override;

private:
    std::string fileName;
};

class ConsoleReader : public Reader
{
public:
    ConsoleReader() = default;
    std::string readInput() const override;
};

class StringReader : public Reader
{
public:
    explicit StringReader(std::string input);
    std::string readInput() const override;

private:
    std::string input;
};

#endif // Reader_h