#include "editor_view.h"
#include <iostream>
#include <algorithm>

EditorView::EditorView() : show_raw_text(false), ctrl_shift_alt_o_pressed(false) {
    // Initialize ncurses
    main_win = initscr();
    cbreak();
    noecho();
    keypad(main_win, TRUE);
    curs_set(1);
    timeout(50);  // Non-blocking mode timeout
    
    // Enable UTF-8 support
    setlocale(LC_ALL, "");
    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLACK);    // Text color
        init_pair(2, COLOR_CYAN, COLOR_BLACK);     // Status bar color
        init_pair(3, COLOR_BLACK, COLOR_WHITE);    // Selected text color
    }
    
    // Get window dimensions
    getmaxyx(main_win, rows, cols);
    status_bar_row = rows - 1;
}

EditorView::~EditorView() {
    // Clean up ncurses
    endwin();
}

void EditorView::render(const EditorModel& model) {
    clear();
    draw_text(model);
    draw_status_bar(model);
    move_cursor(model);
    refresh();
}

void EditorView::draw_text(const EditorModel& model) {
    const auto& lines = model.get_lines();
    int offset_y = model.get_offset_y();
    int visible_lines = std::min(rows - 1, static_cast<int>(lines.size()) - offset_y);
    bool has_selection = model.selection_active();
    
    // Determine selection range for highlighting
    int sel_start_y = has_selection ? std::min(model.get_select_start_y(), model.get_select_end_y()) : 0;
    int sel_end_y = has_selection ? std::max(model.get_select_start_y(), model.get_select_end_y()) : 0;
    
    for (int i = 0; i < visible_lines; i++) {
        int line_num = offset_y + i;
        const std::string& line = lines[line_num];
        
        int x = 0;
        bool in_selection = has_selection && (line_num >= sel_start_y && line_num <= sel_end_y);
        
        for (size_t c_idx = 0; c_idx < line.length(); c_idx++) {
            char c = line[c_idx];
            std::string display_char;
            
            // Determine whether to apply transformation
            if (show_raw_text) {
                display_char = std::string(1, c);
            } else {
                display_char = transformer.apply_transform(c);
            }
            
            // Ensure we don't exceed screen width
            if (x + static_cast<int>(display_char.length()) >= cols) {
                break;
            }
            
            // Handle selection highlighting
            if (in_selection) {
                bool is_selected = false;
                
                if (line_num > sel_start_y && line_num < sel_end_y) {
                    // Fully selected line
                    is_selected = true;
                } else if (line_num == sel_start_y && line_num == sel_end_y) {
                    // Single line selection
                    int start_x = std::min(model.get_select_start_x(), model.get_select_end_x());
                    int end_x = std::max(model.get_select_start_x(), model.get_select_end_x());
                    is_selected = (c_idx >= static_cast<size_t>(start_x) && c_idx < static_cast<size_t>(end_x));
                } else if (line_num == sel_start_y) {
                    // Selection start line
                    is_selected = (c_idx >= static_cast<size_t>(model.get_select_start_x()));
                } else if (line_num == sel_end_y) {
                    // Selection end line
                    is_selected = (c_idx < static_cast<size_t>(model.get_select_end_x()));
                }
                
                if (is_selected) {
                    attron(COLOR_PAIR(3));  // Invert colors for selection
                }
            }
            
            // Draw character(s)
            mvprintw(i, x, "%s", display_char.c_str());
            x += display_char.length();
            
            // Turn off selection highlighting
            if (in_selection) {
                attroff(COLOR_PAIR(3));
            }
        }
    }
}

void EditorView::draw_status_bar(const EditorModel& model) {
    attron(COLOR_PAIR(2));
    
    std::string filename = model.get_filename();
    
    std::string status = " " + (filename.empty() ? "Untitled" : filename) + 
                        " | Line: " + std::to_string(model.get_cursor_y() + 1) + 
                        "/" + std::to_string(model.get_line_count()) + 
                        " | Col: " + std::to_string(model.get_cursor_x() + 1) +
                        " | Shortcuts: Ctrl+S(Save) Ctrl+Q(Quit) "
                        "Ctrl+C(Copy) Ctrl+X(Cut) Ctrl+V(Paste) "
                        "Shift+Arrows(Select)";
    
    // Fill remaining space
    if (static_cast<int>(status.length()) < cols) {
        status += std::string(cols - status.length(), ' ');
    } else {
        status = status.substr(0, cols);
    }
    
    mvprintw(status_bar_row, 0, "%s", status.c_str());
    
    // Show status message
    std::string msg = model.get_status_message();
    if (!msg.empty()) {
        msg = " " + msg + " ";
        if (static_cast<int>(msg.length()) > cols) {
            msg = msg.substr(0, cols - 3) + "...";
        }
        int msg_x = std::max(0, cols - static_cast<int>(msg.length()));
        mvprintw(status_bar_row, msg_x, "%s", msg.c_str());
    }
    
    attroff(COLOR_PAIR(2));
}

void EditorView::move_cursor(const EditorModel& model) {
    move(model.get_cursor_y() - model.get_offset_y(), model.get_cursor_x());
}

std::string EditorView::prompt_filename() {
    echo();  // Enable echo for input
    std::string input;
    
    // Show prompt
    attron(COLOR_PAIR(2));
    mvprintw(status_bar_row, 0, "Filename: ");
    refresh();
    
    int ch;
    while ((ch = getch()) != '\n') {  // Until Enter is pressed
        if (ch == KEY_BACKSPACE || ch == 127) {  // Backspace
            if (!input.empty()) {
                input.pop_back();
                // Clear last character
                mvaddch(status_bar_row, 10 + input.length(), ' ');
                refresh();
            }
        } else if (isprint(ch)) {  // Printable characters
            input += static_cast<char>(ch);
        }
        
        // Show current input
        mvprintw(status_bar_row, 10, "%s", input.c_str());
        refresh();
    }
    
    noecho();  // Disable echo
    return input;
}

void EditorView::handle_resize() {
    getmaxyx(main_win, rows, cols);
    status_bar_row = rows - 1;
}

int EditorView::get_input() {
    return getch();
}

int EditorView::get_visible_rows() const {
    return rows - 1;  // Subtract status bar
}

// Set transformation based on file extension
void EditorView::set_transform_by_extension(const std::string& extension) {
    if (extension == "t16") {
        transformer.set_effect_by_name("Hex Display");
    } else if (extension == "txx") {
        transformer.set_effect_by_name("Asterisk Replace");
    } else if (extension == "trv") {
        transformer.set_effect_by_name("Character Reverse");
    } else if (extension == "t02") {
        transformer.set_effect_by_name("Binary Display");
    } else if (extension == "taa") {
        transformer.set_effect_by_name("Amino Acid Code");
    } else {
        transformer.set_effect_by_name("Normal Display");
    }
}

// Handle Ctrl+Shift+Alt+O key combination state
void EditorView::set_ctrl_shift_alt_o(bool pressed) {
    ctrl_shift_alt_o_pressed = pressed;
    show_raw_text = pressed;  // Show raw text when pressed
}
    