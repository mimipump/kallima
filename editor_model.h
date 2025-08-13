#ifndef EDITOR_MODEL_H
#define EDITOR_MODEL_H

#include <vector>
#include <string>

class EditorModel {
private:
    std::vector<std::string> lines;  // Text content
    std::string filename;            // Current filename
    std::string status_message;      // Status message
    std::string clipboard;           // Clipboard buffer
    
    // Cursor position
    int cursor_x;
    int cursor_y;
    int offset_y;  // Vertical scroll offset
    
    // Selection information
    bool has_selection;
    int select_start_x, select_start_y;
    int select_end_x, select_end_y;

public:
    EditorModel();
    
    // File operations
    void load_file(const std::string& fname);
    bool save_file();
    void set_filename(const std::string& fname);
    
    // Cursor operations
    void move_cursor_left();
    void move_cursor_right();
    void move_cursor_up();
    void move_cursor_down();
    void adjust_scroll(int visible_rows);
    
    // Text editing operations
    void insert_char(char c);
    void delete_char();
    void new_line();
    void reset_cursor();
    
    // Copy, cut, paste operations
    void copy_selection();
    void cut_selection();
    void paste_from_clipboard();
    void start_selection();
    void update_selection();
    void clear_selection();
    bool selection_active() const;
    
    // Getters for view
    const std::vector<std::string>& get_lines() const;
    int get_cursor_x() const;
    int get_cursor_y() const;
    int get_offset_y() const;
    const std::string& get_filename() const;
    std::string get_status_message();
    int get_line_count() const;
    std::string get_file_extension() const;
    
    // Selection getters
    int get_select_start_x() const;
    int get_select_start_y() const;
    int get_select_end_x() const;
    int get_select_end_y() const;
};

#endif // EDITOR_MODEL_H
    