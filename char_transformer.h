#ifndef CHAR_TRANSFORMER_H
#define CHAR_TRANSFORMER_H

#include <string>
#include <vector>
#include <functional>

// Character transformation function type: input a character, return transformed character
using CharTransformFunc = std::function<char(char)>;

// Special character transformation function type: input a character, return transformed string
using SpecialCharTransformFunc = std::function<std::string(char)>;

// Transformation effect information structure
struct TransformEffect {
    std::string name;                // Effect name
    CharTransformFunc transform;     // Transformation function
    bool is_special;                 // Whether it's a special transformation (returns multiple characters)
    SpecialCharTransformFunc special_transform;  // Special transformation function
};

// Character transformer manager class
class CharTransformer {
private:
    std::vector<TransformEffect> effects;  // All available transformation effects
    int current_index;                     // Currently selected transformation effect index

    // Initialize all transformation effects
    void initialize_effects();

public:
    CharTransformer();
    
    // Get current transformation effect name
    std::string get_current_effect_name() const;
    
    // Apply current transformation effect to a single character
    std::string apply_transform(char c) const;
    
    // Get all transformation effect names
    std::vector<std::string> get_all_effect_names() const;
    
    // Set transformation effect by name
    void set_effect_by_name(const std::string& name);
};

#endif // CHAR_TRANSFORMER_H
    