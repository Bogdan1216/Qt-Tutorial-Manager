#ifndef A6_7_BOGDAN1216_TUTORIALVALIDATOR_H
#define A6_7_BOGDAN1216_TUTORIALVALIDATOR_H
#include "../domain/Tutorial.h"

class TutorialValidator {
public:
    /*
     * Validates a tutorial.
     * Input: tutorial - Tutorial object.
     * Precondition: true.
     * Output: throws ValidationException if the tutorial is invalid.
     * Postcondition: tutorial is not modified.
     */
    void validate(const Tutorial& tutorial) const;
};
#endif //A6_7_BOGDAN1216_TUTORIALVALIDATOR_H
