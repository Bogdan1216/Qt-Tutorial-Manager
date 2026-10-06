#include "TutorialValidator.h"
#include "../exceptions/ValidationException.h"
#include <string>

void TutorialValidator::validate(const Tutorial& tutorial) const {
    std::string errors;

    if (tutorial.getTitle().empty()) {
        errors += "The title cannot be empty.\n";
    }

    if (tutorial.getPresenter().empty()) {
        errors += "The presenter cannot be empty.\n";
    }

    if (tutorial.getDurationMinutes() < 0) {
        errors += "The duration minutes must be >= 0.\n";
    }

    if (tutorial.getDurationSeconds() < 0 || tutorial.getDurationSeconds() > 59) {
        errors += "The duration seconds must be between 0 and 59.\n";
    }

    if (tutorial.getLikes() < 0) {
        errors += "The number of likes must be >= 0.\n";
    }

    if (tutorial.getLink().empty()) {
        errors += "The link cannot be empty.\n";
    }

    if (!errors.empty()) {
        throw ValidationException(errors);
    }
}