#include "MyException.h"
#include "Tester.h"
MyException::MyException(std::string msg) :exception(msg.c_str()) {}

MyException::~MyException() {}

const char* MyException::what() const noexcept {
    Tester::setExceptionInfo(std::exception::what());
    return std::exception::what();
}


NoCommandException::NoCommandException(std::string msg) :MyException(setMessage(msg)) {}

std::string NoCommandException::setMessage(std::string msg) const {
    return msg + " is not recognized as an internal or external command.";
}


FileNotFoundException::FileNotFoundException(std::string msg) :MyException(setMessage(msg)) {}

std::string FileNotFoundException::setMessage(std::string msg) const {
    return "File Not Found Error: File \'" + msg + "\' doesn't exist or you don't have required permissions.";
}


FileAlreadyExistsException::FileAlreadyExistsException(std::string msg) :MyException(setMessage(msg)) {}

std::string FileAlreadyExistsException::setMessage(std::string msg) const {
    return "Error! File " + msg + " already exists!";
}


InvalidArgumentException::InvalidArgumentException(std::string msg) :MyException(setMessage(msg)) {}

std::string InvalidArgumentException::setMessage(std::string msg) const {
    return "Invalid Argument Error: You passed either too many or too few arguments or they weren't the right type.";
}


IncompleteQuotationException::IncompleteQuotationException(std::string msg) :MyException(setMessage(msg)) {}

std::string IncompleteQuotationException::setMessage(std::string msg) const {
    return "Incomplete Quotation Error: You haven't closed one of your quotation marks.";
}


NoInputException::NoInputException(std::string msg) :MyException(setMessage(msg)) {}

std::string NoInputException::setMessage(std::string message) const {
    return "No input Error: Your input is empty or consists of only whitespaces.";
}


IStreamRedirectionException::IStreamRedirectionException(std::string msg) :MyException(setMessage(msg)) {}

std::string IStreamRedirectionException::setMessage(std::string message) const {
    return "Input stream redirection was not used correctly.";
}


OStreamRedirectionException::OStreamRedirectionException(std::string msg) :MyException(setMessage(msg)) {}

std::string OStreamRedirectionException::setMessage(std::string message) const {
    return "Output stream redirection was not used correctly.";
}

CommandPipePositionException::CommandPipePositionException(std::string msg) :MyException(setMessage(msg)) {}

std::string CommandPipePositionException::setMessage(std::string message) const {
    return "At least one command you used is not in a right position in pipe.";
}


TrCommandException::TrCommandException(std::string msg) :MyException(setMessage(msg)) {}

std::string TrCommandException::setMessage(std::string message) const {
    return "Tr command what argument can't be empty.";
}

FileCantBeDeletedException::FileCantBeDeletedException(std::string msg) :MyException(setMessage(msg)) {}

std::string FileCantBeDeletedException::setMessage(std::string message) const {
    return "File " + message + " can't be deleted because"
        + " it doesn't exist, you don't have required permissions or is currently used by another proccess.";
}
