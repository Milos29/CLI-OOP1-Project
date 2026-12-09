#include "MyException.h"

MyException::MyException(const std::string& msg) : std::runtime_error(msg) {}

NoCommandException::NoCommandException(const std::string& msg)
    : MyException(msg + " is not recognized as an internal or external command.") {
}

FileNotFoundException::FileNotFoundException(const std::string& msg)
    : MyException("File Not Found Error: File \'" + msg + "\' doesn't exist or you don't have required permissions.") {
}

FileCantBeDeletedException::FileCantBeDeletedException(const std::string& msg)
    : MyException("File " + msg + " can't be deleted because it doesn't exist, you don't have required permissions or is currently used by another proccess.") {
}

FileAlreadyExistsException::FileAlreadyExistsException(const std::string& msg)
    : MyException("Error! File " + msg + " already exists!") {
}

InvalidArgumentException::InvalidArgumentException(const std::string&)
    : MyException("Invalid Argument Error: You passed either too many or too few arguments or they weren't the right type.") {
}

IncompleteQuotationException::IncompleteQuotationException(const std::string&)
    : MyException("Incomplete Quotation Error: You haven't closed one of your quotation marks.") {
}

NoInputException::NoInputException(const std::string&)
    : MyException("No input Error: Your input is empty or consists of only whitespaces.") {
}

IStreamRedirectionException::IStreamRedirectionException(const std::string&)
    : MyException("Input stream redirection was not used correctly.") {
}

OStreamRedirectionException::OStreamRedirectionException(const std::string&)
    : MyException("Output stream redirection was not used correctly.") {
}

CommandPipePositionException::CommandPipePositionException(const std::string&)
    : MyException("At least one command you used is not in a right position in pipe.") {
}

TrCommandException::TrCommandException(const std::string&)
    : MyException("Tr command what argument can't be empty.") {
}