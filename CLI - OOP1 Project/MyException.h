#ifndef MyException_h
#define MyException_h


#include <exception>
#include <string>


// Exception class for handling all expected exceptions
class MyException :public std::exception
{
public:
    MyException(std::string msg);
    virtual ~MyException();
    const char* what()const noexcept override;

protected:
    virtual std::string setMessage(std::string message) const = 0;
};


class NoCommandException :public MyException
{
public:
    NoCommandException(std::string msg);

protected:
    virtual std::string setMessage(std::string message) const override;
};


class FileNotFoundException :public MyException
{
public:
    FileNotFoundException(std::string msg);

protected:
    virtual std::string setMessage(std::string message) const override;
};

class FileCantBeDeletedException :public MyException
{
public:
    FileCantBeDeletedException(std::string msg);

protected:
    virtual std::string setMessage(std::string message) const override;
};


class FileAlreadyExistsException :public MyException
{
public:
    FileAlreadyExistsException(std::string msg);

protected:
    virtual std::string setMessage(std::string message) const override;
};


class InvalidArgumentException :public MyException
{
public:
    InvalidArgumentException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class IncompleteQuotationException :public MyException
{
public:
    IncompleteQuotationException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class NoInputException :public MyException
{
public:
    NoInputException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class IStreamRedirectionException :public MyException
{
public:
    IStreamRedirectionException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class OStreamRedirectionException :public MyException
{
public:
    OStreamRedirectionException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class CommandPipePositionException :public MyException
{
public:
    CommandPipePositionException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


class TrCommandException :public MyException
{
public:
    TrCommandException(std::string msg = "");

protected:
    virtual std::string setMessage(std::string message) const override;
};


#endif // MyException_h

