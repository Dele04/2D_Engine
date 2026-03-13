/** \file main.cpp*/
#include "Engine.h"
#include <iostream>

int main() {
    try {
        std::cout << "Program is starting" << std::endl;

        /// engine object
        Engine myGameEngine;

        /// To initiliaze the graphics library and settings
        myGameEngine.init();

        /// To run the main loop
        myGameEngine.run();

    }
    catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return -1;
    }
    catch (...) {
        std::cerr << "An unknown error occurred." << std::endl;
        return -1;
    }
    

    std::cout << "Program finished successfully." << std::endl;
    ///engine destructor called automatically.
    return 0;
}