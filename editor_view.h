#ifndef EDITOR_VIEW_H
#define EDITOR_VIEW_H

#include <ncurses.h>
#include "editor_model.h"
#include "char_transformer.h"

class EditorView {
private:
    WINDOW* main_win;
    int rows;
    int cols;
    int status_bar_row;
    CharTransformer transformer;  // Character transformation manager
    bool show_raw_text;           // Whether to show raw text (no transformations)
    bool ctrl_shift_alt_o_pressed;// Track special key combination state

public:
    EditorView();
    ~EditorView();
    
    // Draw entire interface
    void render(const EditorModel& model);
    
    // Draw text content
    void draw_text(const EditorModel& model);
    
    // Draw status bar
    void draw_status_bar(const EditorModel& model);
    
    // Move cursor
    void move_cursor(const EditorModel& model);
    
    // Prompt user for filename
    std::string prompt_filename();
    
    // Handle window resize
    void handle_resize();
    
    // Get user input
    int get_input();
    
    // Get number of visible rows
    int get_visible_rows() const;
    
    // Set transformation based on file extension
    void set_transform_by_extension(const std::string& extension);
    
    // Handle Ctrl+Shift+Alt+O key combination state
    void set_ctrl_shift_alt_o(bool pressed);
};

#endif // EDITOR_VIEW_H
    