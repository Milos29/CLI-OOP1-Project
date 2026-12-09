#ifndef Writer_h
#define Writer_h

#include "Parser.h"

#include <memory>
#include <string>

class Writer
{
public:
    virtual ~Writer() = default;
    virtual void writeOutput(const std::string& output) const = 0;
    static std::unique_ptr<Writer> createFromParsed(const ParsedCommand& cmd, bool isPipedOutput);

protected:
    Writer() = default;
};

class FileWriter : public Writer
{
public:
    FileWriter(std::string fileName, bool shouldAppend = false);
    void writeOutput(const std::string& output) const override;

private:
    std::string fileName;
    bool shouldAppend;
};

class ConsoleWriter : public Writer
{
public:
    ConsoleWriter() = default;
    void writeOutput(const std::string& output) const override;
};

#endif // Writer_h