// Mentcare Hospital System - Email validation.
// REFACTOR phase: same behaviour as the Green phase, cleaner design.
//
// Refactoring changes:
//  1. Magic numbers replaced by named constants.
//  2. The long if-chain split into small helper functions (one job each).
//  3. Manual loop for counting '@' replaced by find / rfind.
//  4. Duplicated dot checks merged into one reusable function.
#include "EmailValidator.h"

namespace {

const std::size_t MAX_EMAIL_LENGTH = 254;
const std::size_t MIN_TLD_LENGTH = 2;

// A part must not start/end with a dot or contain two dots in a row.
bool hasValidDots(const std::string& part) {
    return part.front() != '.' && part.back() != '.' &&
           part.find("..") == std::string::npos;
}

// Not empty, within max length, no spaces, exactly one '@'.
bool hasValidShape(const std::string& email) {
    if (email.empty() || email.size() > MAX_EMAIL_LENGTH) return false;
    if (email.find(' ') != std::string::npos) return false;
    std::size_t at = email.find('@');
    return at != std::string::npos && at == email.rfind('@');
}

// Part before '@', e.g. "dr.ahmed".
bool isValidLocalPart(const std::string& local) {
    return !local.empty() && hasValidDots(local);
}

// Part after '@', e.g. "clinic.mentcare.ly".
bool isValidDomain(const std::string& domain) {
    if (domain.empty() || domain.find('.') == std::string::npos || !hasValidDots(domain)) {
        return false;
    }
    std::string topLevelDomain = domain.substr(domain.rfind('.') + 1);
    return topLevelDomain.size() >= MIN_TLD_LENGTH;
}

}  // namespace

bool EmailValidator::isValid(const std::string& email) const {
    if (!hasValidShape(email)) {
        return false;
    }
    std::size_t at = email.find('@');
    return isValidLocalPart(email.substr(0, at)) && isValidDomain(email.substr(at + 1));
}
