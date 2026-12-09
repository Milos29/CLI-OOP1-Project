#ifndef Reader_h
#define Reader_h


#include <string>
#include<memory>


// Abstract class for all readers
class Reader
{
public:
    virtual ~Reader();
    static Reader* createReader(std::string inputStream, bool isPipeReader = false);
    virtual std::string readInput() const = 0;

protected:
    Reader();
};


class FileReader : public Reader
{
public:
    FileReader(std::string fileName);
    virtual std::string readInput() const override;

private:
    std::string fileName;
};


class ConsoleReader :public Reader
{
public:
    ConsoleReader();
    virtual std::string readInput() const override;
};

class PipeReader :public Reader
{
public:
    PipeReader();
    virtual std::string readInput() const override;
};

class StringReader :public Reader
{
public:
    StringReader(std::string input);
    virtual std::string readInput() const override;

private:
    std::string input;
};


#endif // Reader_h
