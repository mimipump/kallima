#include "editor_controller.h"
#include <cctype>
#include <ncurses.h>

EditorController::EditorController() : shift_pressed(false), 
    ctrl_pressed(false), alt_pressed(false) {}

void EditorController::load_file(const std::string& filename) {
    model.load_file(filename);
    // Set transformation based on file extension
    view.set_transform_by_extension(model.get_file_extension());
}

void EditorController::run() {
    bool running = true;
    
    while (running) {
        // Adjust scrolling
        model.adjust_scroll(view.get_visible_rows());
        
        // Render interface
        view.render(model);
        
        // Handle user input
        int key = view.get_input();
        running = handle_input(key);
    }
}

bool EditorController::handle_input(int key) {
    // Track modifier key states
    switch (key) {
        case KEY_SHIFT:
            shift_pressed = true;
            return true;
        case KEY_CTRL:
            ctrl_pressed = true;
            return true;
        case KEY_ALT:
            alt_pressed = true;
            return true;
        case KEY_RELEASE_SHIFT:
            shift_pressed = false;
            view.set_ctrl_shift_alt_o(false);
            return true;
        case KEY_RELEASE_CTRL:
            ctrl_pressed = false;
            view.set_ctrl_shift_alt_o(false);
            return true;
        case KEY_RELEASE_ALT:
            alt_pressed = false;
            view.set_ctrl_shift_alt_o(false);
            return true;
    }
    
    // Handle Ctrl+Shift+Alt+O combination - show raw text
    if (ctrl_pressed && shift_pressed && alt_pressed && key == 'o') {
        view.set_ctrl_shift_alt_o(true);
        return true;
    }
    
    // Handle other shortcuts
    if (ctrl_pressed) {
        switch (key) {
            case 19:  // Ctrl+S - Save
                model.save_file();
                return true;
            case 17:  // Ctrl+Q - Quit
                return false;
            case 'c':  // Ctrl+C - Copy
                model.copy_selection();
                model.clear_selection();
                shift_pressed = false;
                return true;
            case 'x':  // Ctrl+X - Cut
                model.cut_selection();
                shift_pressed = false;
                return true;
            case 'v':  // Ctrl+V - Paste
                model.paste_from_clipboard();
                return true;
        }
    }
    
    // Handle Shift+arrow keys for text selection
    if (shift_pressed) {
        switch (key) {
            case KEY_LEFT:
                if (!model.selection_active()) {
                    model.start_selection();
                }
                model.move_cursor_left();
                return true;
            case KEY_RIGHT:
                if (!model.selection_active()) {
                    model.start_selection();
                }
                model.move_cursor_right();
                return true;
            case KEY_UP:
                if (!model.selection_active()) {
                    model.start_selection();
                }
                model.move_cursor_up();
                return true;
            case KEY_DOWN:
                if (!model.selection_active()) {
                    model.start_selection();
                }
                model.move_cursor_down();
                return true;
        }
    } else if (model.selection_active()) {
        // Clear selection when Shift is released
        model.clear_selection();
    }
    
    // Handle other keys
    switch (key) {
        case KEY_RESIZE:  // Window resize
            view.handle_resize();
            break;
            
        // Editing operations
        case '\n':  // Enter key - new line
            model.new_line();
            break;
        case KEY_BACKSPACE:
        case 127:  // Backspace
            model.delete_char();
            break;
            
        // Cursor movement
        case KEY_LEFT:
            model.move_cursor_left();
            break;
        case KEY_RIGHT:
            model.move_cursor_right();
            break;
        case KEY_UP:
            model.move_cursor_up();
            break;
        case KEY_DOWN:
            model.move_cursor_down();
            break;
            
        // Insert characters
        default:
            if (isprint(key)) {
                model.insert_char(static_cast<char>(key));
            }
    }
    
    return true;
}
    