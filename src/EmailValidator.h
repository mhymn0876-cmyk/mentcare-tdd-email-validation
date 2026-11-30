// Mentcare Hospital System - Email validation (interface).
#ifndef EMAIL_VALIDATOR_H
#define EMAIL_VALIDATOR_H

#include <string>

class EmailValidator {
public:
    bool isValid(const std::string& email) const;
};

#endif  // EMAIL_VALIDATOR_H
