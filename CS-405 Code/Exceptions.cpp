// Exceptions.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <stdexcept> // For standard exceptions (std::runtime_error)
#include <exception> // For std::exception

// 1. Define CustomException FIRST, before any function tries to use it
class CustomException : public std::exception {
public:
    const char* what() const noexcept override {
        return "Custom Exception: An error occurred in custom application logic.";
    }
};
 


bool do_even_more_custom_application_logic()
{
  // TODO: Throw any standard exception
  throw std::runtime_error("An error occurred in do_even_more_custom_application_logic.");

    std::cout << "Running Even More Custom Application Logic." << std::endl;

    return true;
}

void do_custom_application_logic()
{
  // TODO: Wrap the call to do_even_more_custom_application_logic()
  //  with an exception handler that catches std::exception, displays
  //  a message and the exception.what(), then continues processing
  std::cout << "Running Custom Application Logic." << std::endl;

    // Wrap the call to do_even_more_custom_application_logic() with an exception handler
    // that catches std::exception, displays a message and exception.what(), then continues
    try {
        if(do_even_more_custom_application_logic())
        { 
            std::cout << "Even More Custom Application Logic Succeeded." << std::endl;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Caught exception in do_custom_application_logic: " << e.what() << std::endl;
    }
     // Throw a custom exception derived from std::exception to be caught explicitly in main
    throw CustomException{};

    std::cout << "Leaving Custom Application Logic." << std::endl;
}

float divide(float num, float den)
{
  // TODO: Throw an exception to deal with divide by zero errors using
  //  a standard C++ defined exception
   // Throw an exception to deal with divide by zero errors using a standard C++ defined exception
    if (den == 0.0f) {
        throw std::invalid_argument("Division by zero error.");
    }
  return (num / den);
}

void do_division()
{
  //  TODO: create an exception handler to capture ONLY the exception thrown
  //  by divide.

  float numerator = 10.0f;
  float denominator = 0;

    // Create an exception handler to capture ONLY the exception thrown by divide
  try {
    auto result = divide(numerator, denominator);
    std::cout << "divide(" << numerator << ", " << denominator << ") = " << result << std::endl;
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "Caught division exception: " << e.what() << std::endl;
  }
}

int main()
{
  std::cout << "Exceptions Tests!" << std::endl;

  // TODO: Create exception handlers that catch (in this order):
  //  your custom exception
  //  std::exception
  //  uncaught exception 
  //  that wraps the whole main function, and displays a message to the console.
  // Exception handlers wrapping main, ordered from most specific to most general
  try {
    do_division();
    do_custom_application_logic();
  }
  catch (const CustomException& e) {
    std::cerr << "Caught custom exception: " << e.what() << std::endl;
  }
  catch (const std::exception& e) {
    std::cerr << "Caught standard exception: " << e.what() << std::endl;
  }
  catch (...) {
    std::cerr << "Caught an uncaught exception." << std::endl;
  }

  return 0;
}
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu