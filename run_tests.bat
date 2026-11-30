@echo off
REM Compile and run the unit tests (Windows - needs g++ from MinGW / Code::Blocks / Dev-C++)
g++ -std=c++17 -Wall -o run_tests.exe src\EmailValidator.cpp test\EmailValidatorTest.cpp && run_tests.exe
pause
