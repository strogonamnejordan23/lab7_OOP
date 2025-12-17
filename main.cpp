#include <iostream>
#include "include/GameEngine.h"

int main() {
    try {
        GameEngine engine;
        engine.start(50);
        
        std::cout << "\nGame finished successfully!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}