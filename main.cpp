#include "editor_controller.h"
#include <stdexcept>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        EditorController controller;
        
        // Load file if provided
        if (argc > 1) {
            controller.load_file(argv[1]);
        }
        
        controller.run();
    } catch (const std::exception& e) {
        std::cerr << "Editor error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
    