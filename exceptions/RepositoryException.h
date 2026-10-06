#ifndef A6_7_BOGDAN1216_REPOSITORYEXCEPTION_H
#define A6_7_BOGDAN1216_REPOSITORYEXCEPTION_H
#include <exception>
#include <string>

class RepositoryException : public std::exception {
private:
    std::string message;

public:
    explicit RepositoryException(const std::string& message) : message(message) {
    }

    const char* what() const noexcept override {
        return this->message.c_str();
    }
};

#endif //A6_7_BOGDAN1216_REPOSITORYEXCEPTION_H
