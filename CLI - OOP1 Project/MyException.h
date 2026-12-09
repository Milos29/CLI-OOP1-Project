#ifndef MyException_h
#define MyException_h

#include <stdexcept>
#include <string>

class MyException : public std::runtime_error
{
public:
    explicit MyException(const std::string& msg);
    virtual ~MyException() = default;
};

class NoCommandException : public MyException
{
public:
    explicit NoCommandException(const std::string& msg);
};

class FileNotFoundException : public MyException
{
public:
    explicit FileNotFoundException(const std::string& msg);
};

class FileCantBeDeletedException : public MyException
{
public:
    explicit FileCantBeDeletedException(const std::string& msg);
};

class FileAlreadyExistsException : public MyException
{
public:
    explicit FileAlreadyExistsException(const std::string& msg);
};

class InvalidArgumentException : public MyException
{
public:
    explicit InvalidArgumentException(const std::string& msg = "");
};

class IncompleteQuotationException : public MyException
{
public:
    explicit IncompleteQuotationException(const std::string& msg = "");
};

class NoInputException : public MyException
{
public:
    explicit NoInputException(const std::string& msg = "");
};

class IStreamRedirectionException : public MyException
{
public:
    explicit IStreamRedirectionException(const std::string& msg = "");
};

class OStreamRedirectionException : public MyException
{
public:
    explicit OStreamRedirectionException(const std::string& msg = "");
};

class CommandPipePositionException : public MyException
{
public:
    explicit CommandPipePositionException(const std::string& msg = "");
};

class TrCommandException : public MyException
{
public:
    explicit TrCommandException(const std::string& msg = "");
};

#endif // MyException_h