# Mentcare – Assignment 10: TDD cycle (Red – Green – Refactor) in C++

Email validation function for the **Mentcare hospital system**, built with Test-Driven Development in **C++17**.

Tests use `test/mini_test.h`: a tiny one-file test harness written in the same style as JUnit / GoogleTest
(no installation needed):

| JUnit (lecture) | This project |
|---|---|
| `@Before setUp()` | `void SetUp() override` |
| `@After tearDown()` | `void TearDown() override` |
| `@Test` | `TEST_F(Fixture, Name)` |
| `assertTrue / assertFalse / assertEquals` | `EXPECT_TRUE / EXPECT_FALSE / EXPECT_EQ` |

## Validation rules
1. Not empty
2. Exactly one `@`
3. Local part and domain are not empty
4. Domain contains a dot, top-level domain has at least 2 letters
5. No spaces
6. No leading/trailing dot and no two consecutive dots
7. Maximum length 254 characters (boundary: 254 accepted, 255 rejected)

## TDD history (one commit per phase – see `git log`)
| Commit | Phase | Result |
|---|---|---|
| 1 | RED – 15 tests written first, function is an empty stub | 15 failed |
| 2 | GREEN – simplest code that passes all tests | 15 passed |
| 3 | REFACTOR – constants + small helper functions, tests unchanged | 15 passed |

## Structure
```
src/EmailValidator.h           class interface
src/EmailValidator.cpp         production code
test/EmailValidatorTest.cpp    unit tests (Setup -> Call -> Assert)
test/mini_test.h               test harness
run_tests.bat / run_tests.sh   compile and run
```

## Run
Windows (MinGW / Code::Blocks / Dev-C++ g++ in PATH): double-click `run_tests.bat`  
Linux / macOS: `./run_tests.sh`

Or manually:
```
g++ -std=c++17 -o run_tests src/EmailValidator.cpp test/EmailValidatorTest.cpp
run_tests
```
