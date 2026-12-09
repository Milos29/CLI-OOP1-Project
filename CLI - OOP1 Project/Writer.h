#ifndef Writer_h
#define Writer_h


#include <fstream>
#include <string>
#include<memory>


class Writer
{
public:
    virtual ~Writer();
    virtual void writeOutput(const std::string& output) const = 0;
    static Writer* createWriter(std::string outputName, bool isPipeWriter = false);

protected:
    Writer();
};


class FileWriter : public Writer
{
public:
    FileWriter(std::string fileName, bool shouldAppend = false);
    virtual void writeOutput(const std::string& output) const override;

private:
    std::string fileName;
    bool shouldAppend;
};


class ConsoleWriter :public Writer
{
public:
    ConsoleWriter();
    virtual void writeOutput(const std::string& output) const override;
    void write(const std::string& output) const;
};


class PipeWriter :public Writer
{
public:
    PipeWriter();
    virtual void writeOutput(const std::string& output) const override;
};


#endif // Writer_h
