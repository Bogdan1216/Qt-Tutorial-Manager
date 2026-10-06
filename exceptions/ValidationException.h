#ifndef A6_7_BOGDAN1216_VALIDATIONEXCEPTION_H
#define A6_7_BOGDAN1216_VALIDATIONEXCEPTION_H
#include <exception>
#include <string>

class ValidationException : public std::exception {
private:
    std::string message;

public:
    explicit ValidationException(const std::string& message) : message(message) {
    }

    const char* what() const noexcept override {
        return this->message.c_str();
    }
};

#endif //A6_7_BOGDAN1216_VALIDATIONEXCEPTION_H
