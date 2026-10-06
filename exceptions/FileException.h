#ifndef A6_7_BOGDAN1216_FILEEXCEPTION_H
#define A6_7_BOGDAN1216_FILEEXCEPTION_H
#include <exception>
#include <string>

class FileException : public std::exception {
private:
    std::string message;

public:
    explicit FileException(const std::string& message) : message(message) {
    }

    const char* what() const noexcept override {
        return this->message.c_str();
    }
};

#endif //A6_7_BOGDAN1216_FILEEXCEPTION_H
