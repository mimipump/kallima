#ifndef EDITOR_CONTROLLER_H
#define EDITOR_CONTROLLER_H

#include "editor_model.h"
#include "editor_view.h"

class EditorController {
private:
    EditorModel model;
    EditorView view;
    bool shift_pressed;    // Track Shift key state
    bool ctrl_pressed;     // Track Ctrl key state
    bool alt_pressed;      // Track Alt key state

public:
    EditorController();
    
    // Load file
    void load_file(const std::string& filename);
    
    // Run editor main loop
    void run();
    
    // Handle user input
    bool handle_input(int key);
};

#endif // EDITOR_CONTROLLER_H
    