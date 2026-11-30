#!/bin/sh
# Compile and run the unit tests (Linux / macOS)
g++ -std=c++17 -Wall -o run_tests src/EmailValidator.cpp test/EmailValidatorTest.cpp && ./run_tests
