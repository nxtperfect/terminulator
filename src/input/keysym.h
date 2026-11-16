typedef struct {
    const char *keysym;
    const char *value;
} KeyMap;

static const KeyMap keyMappings[] = {
    {"space", " "},      {"colon", ":"},   {"semicolon", ";"}, {"comma", ","},
    {"apostrophe", "'"}, {"period", "."},  {"minus", "-"},     {"equal", "="},
    {"backslash", "\\"}, {"slash", "/"},   {"BackSpace", ""},  {"Return", "\n"},
    {"Shift_L", "^"},    {"Shift_R", "^"},
};

const char *parseSpecialKeysyms(const char *keysym);
