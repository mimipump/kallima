#include "char_transformer.h"
#include <cctype>
#include <cstdio>
#include <algorithm>

// 20 standard amino acids single letter code
// Order corresponds to remainders 0-19, remainder 20 is represented by 'X'
const std::string AMINO_ACIDS = "ARNDCQEGHILKMFPSTWYV";

// Transformation implementations

// 1. No transformation (normal display)
char no_transform(char c) {
    return c;
}

// 2. Case transformation
char case_transform(char c) {
    if (islower(c)) return toupper(c);
    if (isupper(c)) return tolower(c);
    return c;
}

// 3. Character reversal (a↔z, b↔y, ..., A↔Z, B↔Y...)
char reverse_transform(char c) {
    if (islower(c)) return 'z' - (c - 'a');
    if (isupper(c)) return 'Z' - (c - 'A');
    return c;
}

// 4. Asterisk replacement (password-like display)
char asterisk_transform(char c) {
    return isprint(c) ? '*' : c;
}

// 5. Binary display (special transformation, returns multiple characters)
std::string binary_transform(char c) {
    std::string bin_str;
    for (int i = 7; i >= 0; --i) {
        bin_str += ((c >> i) & 1) ? '1' : '0';
    }
    bin_str += ' ';  // Add space separator
    return bin_str;
}

// 6. Hexadecimal display (special transformation)
std::string hex_transform(char c) {
    char hex_str[4];
    snprintf(hex_str, sizeof(hex_str), "%02X ", static_cast<unsigned char>(c));
    return hex_str;
}

// 7. Underscore replacement
char underline_transform(char c) {
    return isprint(c) ? '_' : c;
}

// 8. Amino acid coding transformation
// Divide ASCII value by 21 and take remainder, map to 20 amino acid letters, 'X' for out of range
char amino_acid_transform(char c) {
    // Get unsigned value of the character (0-255)
    unsigned char val = static_cast<unsigned char>(c);
    // Calculate remainder when divided by 21 (0-20)
    int remainder = val % 21;
    
    // 0-19 correspond to 20 amino acids, 20 corresponds to X
    if (remainder < 20) {
        return AMINO_ACIDS[remainder];
    } else {
        return 'X';
    }
}

// CharTransformer implementation

CharTransformer::CharTransformer() : current_index(0) {
    initialize_effects();
}

void CharTransformer::initialize_effects() {
    // Add all transformation effects, including amino acid coding
    effects = {
        {"Normal Display", no_transform, false, {}},
        {"Case Transform", case_transform, false, {}},
        {"Character Reverse", reverse_transform, false, {}},
        {"Asterisk Replace", asterisk_transform, false, {}},
        {"Binary Display", {}, true, binary_transform},
        {"Hex Display", {}, true, hex_transform},
        {"Underscore Replace", underline_transform, false, {}},
        {"Amino Acid Code", amino_acid_transform, false, {}}
    };
}

std::string CharTransformer::get_current_effect_name() const {
    if (current_index >= 0 && current_index < static_cast<int>(effects.size())) {
        return effects[current_index].name;
    }
    return "Unknown";
}

std::string CharTransformer::apply_transform(char c) const {
    if (current_index < 0 || current_index >= static_cast<int>(effects.size())) {
        return std::string(1, c);
    }
    
    const auto& effect = effects[current_index];
    if (effect.is_special && effect.special_transform) {
        return effect.special_transform(c);
    } else if (!effect.is_special && effect.transform) {
        return std::string(1, effect.transform(c));
    }
    
    return std::string(1, c);
}

std::vector<std::string> CharTransformer::get_all_effect_names() const {
    std::vector<std::string> names;
    for (const auto& effect : effects) {
        names.push_back(effect.name);
    }
    return names;
}

void CharTransformer::set_effect_by_name(const std::string& name) {
    for (size_t i = 0; i < effects.size(); ++i) {
        if (effects[i].name == name) {
            current_index = i;
            return;
        }
    }
    // If specified effect not found, use normal display
    current_index = 0;
}
    