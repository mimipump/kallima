#include "editor_model.h"
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <algorithm>
#include <string>

namespace fs = std::filesystem;

EditorModel::EditorModel() : cursor_x(0), cursor_y(0), offset_y(0),
    has_selection(false), select_start_x(0), select_start_y(0),
    select_end_x(0), select_end_y(0) {
    lines.push_back("");  // Initialize with empty document
}

void EditorModel::load_file(const std::string& fname) {
    filename = fname;
    lines.clear();
    
    if (!fs::exists(filename)) {
        status_message = "New file: " + filename;
        lines.push_back("");
        return;
    }
    
    try {
        std::ifstream file(filename, std::ios::binary);
        if (file.is_open()) {
            std::string line;
            while (std::getline(file, line)) {
                lines.push_back(line);
            }
            file.close();
            
            if (lines.empty()) {
                lines.push_back("");
            }
            
            status_message = "Loaded: " + filename;
        } else {
            status_message = "Cannot open file: " + filename;
            lines.push_back("");
        }
    } catch (const std::exception& e) {
        status_message = "Load failed: " + std::string(e.what());
        lines.push_back("");
    }
    
    reset_cursor();
    clear_selection();
}

bool EditorModel::save_file() {
    if (filename.empty()) {
        status_message = "No filename specified";
        return false;
    }
    
    try {
        std::ofstream file(filename, std::ios::binary);
        if (file.is_open()) {
            for (const auto& line : lines) {
                file << line << "\n";
            }
            file.close();
            status_message = "Saved: " + filename;
            return true;
        } else {
            status_message = "Cannot save file: " + filename;
            return false;
        }
    } catch (const std::exception& e) {
        status_message = "Save failed: " + std::string(e.what());
        return false;
    }
}

void EditorModel::set_filename(const std::string& fname) {
    filename = fname;
}

void EditorModel::move_cursor_left() {
    if (cursor_x > 0) {
        cursor_x--;
        if (has_selection) {
            update_selection();
        }
    }
}

void EditorModel::move_cursor_right() {
    if (cursor_x < static_cast<int>(lines[cursor_y].length())) {
        cursor_x++;
        if (has_selection) {
            update_selection();
        }
    }
}

void EditorModel::move_cursor_up() {
    if (cursor_y > 0) {
        cursor_y--;
        cursor_x = std::min(cursor_x, static_cast<int>(lines[cursor_y].length()));
        if (has_selection) {
            update_selection();
        }
    }
}

void EditorModel::move_cursor_down() {
    if (cursor_y < static_cast<int>(lines.size()) - 1) {
        cursor_y++;
        cursor_x = std::min(cursor_x, static_cast<int>(lines[cursor_y].length()));
        if (has_selection) {
            update_selection();
        }
    }
}

void EditorModel::adjust_scroll(int visible_rows) {
    if (cursor_y >= offset_y + visible_rows - 1) {
        offset_y = cursor_y - (visible_rows - 2);
    } else if (cursor_y < offset_y) {
        offset_y = cursor_y;
    }
}

void EditorModel::insert_char(char c) {
    if (has_selection) {
        cut_selection();
    }
    
    lines[cursor_y].insert(cursor_x, 1, c);
    cursor_x++;
}

void EditorModel::delete_char() {
    if (has_selection) {
        cut_selection();
        return;
    }
    
    if (cursor_x > 0) {
        lines[cursor_y].erase(cursor_x - 1, 1);
        cursor_x--;
    } else if (cursor_y > 0) {
        std::string prev_line = lines[cursor_y];
        lines.erase(lines.begin() + cursor_y);
        cursor_y--;
        cursor_x = lines[cursor_y].length();
        lines[cursor_y] += prev_line;
    }
}

void EditorModel::new_line() {
    if (has_selection) {
        cut_selection();
    }
    
    std::string current_line = lines[cursor_y];
    lines[cursor_y] = current_line.substr(0, cursor_x);
    lines.insert(lines.begin() + cursor_y + 1, current_line.substr(cursor_x));
    cursor_y++;
    cursor_x = 0;
}

void EditorModel::reset_cursor() {
    cursor_x = 0;
    cursor_y = 0;
    offset_y = 0;
}

void EditorModel::start_selection() {
    has_selection = true;
    select_start_x = cursor_x;
    select_start_y = cursor_y;
    select_end_x = cursor_x;
    select_end_y = cursor_y;
}

void EditorModel::update_selection() {
    if (has_selection) {
        select_end_x = cursor_x;
        select_end_y = cursor_y;
    }
}

void EditorModel::clear_selection() {
    has_selection = false;
    select_start_x = select_start_y = 0;
    select_end_x = select_end_y = 0;
}

void EditorModel::copy_selection() {
    if (!has_selection) {
        status_message = "No selection";
        return;
    }
    
    clipboard.clear();
    bool first_line = true;
    
    int start_y = std::min(select_start_y, select_end_y);
    int end_y = std::max(select_start_y, select_end_y);
    
    for (int y = start_y; y <= end_y; y++) {
        if (!first_line) {
            clipboard += "\n";
        }
        first_line = false;
        
        int start_x, end_x;
        if (y == start_y && y == end_y) {
            start_x = std::min(select_start_x, select_end_x);
            end_x = std::max(select_start_x, select_end_x);
        } else if (y == start_y) {
            start_x = select_start_x;
            end_x = lines[y].length();
        } else if (y == end_y) {
            start_x = 0;
            end_x = select_end_x;
        } else {
            start_x = 0;
            end_x = lines[y].length();
        }
        
        if (start_x < end_x) {
            clipboard += lines[y].substr(start_x, end_x - start_x);
        }
    }
    
    status_message = "Copied " + std::to_string(clipboard.length()) + " characters";
}

void EditorModel::cut_selection() {
    if (!has_selection) {
        status_message = "No selection";
        return;
    }
    
    copy_selection();
    
    int start_y = std::min(select_start_y, select_end_y);
    int end_y = std::max(select_start_y, select_end_y);
    int start_x = (start_y == select_start_y) ? select_start_x : select_end_x;
    int end_x = (end_y == select_end_y) ? select_end_x : select_start_x;
    
    cursor_x = start_x;
    cursor_y = start_y;
    
    if (start_y == end_y) {
        lines[start_y].erase(start_x, end_x - start_x);
    } else {
        std::string first_part = lines[start_y].substr(0, start_x);
        std::string last_part = lines[end_y].substr(end_x);
        
        lines[start_y] = first_part + last_part;
        lines.erase(lines.begin() + start_y + 1, lines.begin() + end_y + 1);
    }
    
    clear_selection();
    status_message = "Cut " + std::to_string(clipboard.length()) + " characters";
}

void EditorModel::paste_from_clipboard() {
    if (clipboard.empty()) {
        status_message = "Clipboard empty";
        return;
    }
    
    if (has_selection) {
        cut_selection();
    }
    
    size_t pos = 0;
    std::string remaining = clipboard;
    
    while (pos < remaining.length()) {
        size_t newline_pos = remaining.find('\n', pos);
        
        if (newline_pos == std::string::npos) {
            lines[cursor_y].insert(cursor_x, remaining.substr(pos));
            cursor_x += remaining.length() - pos;
            break;
        }
        
        std::string line_part = remaining.substr(pos, newline_pos - pos);
        lines[cursor_y].insert(cursor_x, line_part);
        cursor_x += line_part.length();
        
        new_line();
        pos = newline_pos + 1;
    }
    
    status_message = "Pasted " + std::to_string(clipboard.length()) + " characters";
}

std::string EditorModel::get_file_extension() const {
    if (filename.empty()) return "";
    
    size_t dot_pos = filename.find_last_of('.');
    if (dot_pos == std::string::npos || dot_pos == filename.length() - 1) {
        return "";
    }
    
    std::string ext = filename.substr(dot_pos + 1);
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
    return ext;
}

const std::vector<std::string>& EditorModel::get_lines() const { return lines; }
int EditorModel::get_cursor_x() const { return cursor_x; }
int EditorModel::get_cursor_y() const { return cursor_y; }
int EditorModel::get_offset_y() const { return offset_y; }
const std::string& EditorModel::get_filename() const { return filename; }
std::string EditorModel::get_status_message() { 
    std::string msg = status_message;
    status_message.clear();
    return msg;
}
int EditorModel::get_line_count() const { return lines.size(); }
bool EditorModel::selection_active() const { return has_selection; }

int EditorModel::get_select_start_x() const { return select_start_x; }
int EditorModel::get_select_start_y() const { return select_start_y; }
int EditorModel::get_select_end_x() const { return select_end_x; }
int EditorModel::get_select_end_y() const { return select_end_y; }
    