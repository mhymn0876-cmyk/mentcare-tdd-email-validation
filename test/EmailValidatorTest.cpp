// Mentcare Hospital System - Unit tests for patient/staff email validation.
// TDD - Assignment 10. These tests were written BEFORE the implementation.
// Each test follows the harness structure: Setup -> Call -> Assert.
#include <string>

#include "../src/EmailValidator.h"
#include "mini_test.h"

class EmailValidatorTest : public minitest::Fixture {
protected:
    EmailValidator* validator = nullptr;

    void SetUp() override {          // @Before: fresh object before every test
        validator = new EmailValidator();
    }
    void TearDown() override {       // @After: release the object after every test
        delete validator;
        validator = nullptr;
    }
};

// ---------------- Valid emails ----------------

TEST_F(EmailValidatorTest, ValidPatientEmailIsAccepted) {
    // Call
    bool result = validator->isValid("patient@mentcare.ly");
    // Assert
    EXPECT_TRUE(result);
}

TEST_F(EmailValidatorTest, ValidDoctorEmailWithSubdomainIsAccepted) {
    EXPECT_TRUE(validator->isValid("dr.ahmed@clinic.mentcare.ly"));
}

TEST_F(EmailValidatorTest, ValidEmailWithUnderscoreAndDigitsIsAccepted) {
    EXPECT_TRUE(validator->isValid("nurse_01@hospital.org"));
}

// ---------------- Empty value ----------------

TEST_F(EmailValidatorTest, EmptyEmailIsRejected) {
    EXPECT_FALSE(validator->isValid(""));
}

TEST_F(EmailValidatorTest, EmailWithOnlySpacesIsRejected) {
    EXPECT_FALSE(validator->isValid("   "));
}

// ---------------- The @ symbol ----------------

TEST_F(EmailValidatorTest, EmailWithoutAtSymbolIsRejected) {
    EXPECT_FALSE(validator->isValid("patientmentcare.ly"));
}

TEST_F(EmailValidatorTest, EmailWithTwoAtSymbolsIsRejected) {
    EXPECT_FALSE(validator->isValid("patient@@mentcare.ly"));
}

TEST_F(EmailValidatorTest, EmailWithEmptyLocalPartIsRejected) {
    EXPECT_FALSE(validator->isValid("@mentcare.ly"));
}

TEST_F(EmailValidatorTest, EmailWithEmptyDomainIsRejected) {
    EXPECT_FALSE(validator->isValid("patient@"));
}

// ---------------- Domain rules ----------------

TEST_F(EmailValidatorTest, DomainWithoutDotIsRejected) {
    EXPECT_FALSE(validator->isValid("patient@mentcare"));
}

TEST_F(EmailValidatorTest, TopLevelDomainShorterThanTwoLettersIsRejected) {
    EXPECT_FALSE(validator->isValid("patient@mentcare.l"));
}

// ---------------- Spaces and dots ----------------

TEST_F(EmailValidatorTest, EmailWithSpaceIsRejected) {
    EXPECT_FALSE(validator->isValid("pat ient@mentcare.ly"));
}

TEST_F(EmailValidatorTest, EmailWithMisplacedDotsIsRejected) {
    EXPECT_FALSE(validator->isValid(".patient@mentcare.ly"));
    EXPECT_FALSE(validator->isValid("patient.@mentcare.ly"));
    EXPECT_FALSE(validator->isValid("pa..tient@mentcare.ly"));
    EXPECT_FALSE(validator->isValid("patient@.mentcare.ly"));
}

// ---------------- Boundary values: max length = 254 ----------------

TEST_F(EmailValidatorTest, EmailAtMaxLengthIsAccepted) {
    // Setup
    std::string email = std::string(64, 'a') + "@" + std::string(186, 'b') + ".ly";
    EXPECT_EQ(254u, email.size());
    // Call + Assert
    EXPECT_TRUE(validator->isValid(email));
}

TEST_F(EmailValidatorTest, EmailOverMaxLengthIsRejected) {
    std::string email = std::string(64, 'a') + "@" + std::string(187, 'b') + ".ly";
    EXPECT_EQ(255u, email.size());
    EXPECT_FALSE(validator->isValid(email));
}

int main() {
    return minitest::runAllTests();
}
