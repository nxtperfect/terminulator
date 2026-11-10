#include "../inc/keysym.h"
#include <string.h>

const char *parseSpecialKeysyms(const char *keysym) {
    if (keysym == NULL) {
        return NULL;
    }
    for (size_t i = 0; i < sizeof(keyMappings) / sizeof(keyMappings[0]); i++) {
        if (strcmp(keysym, keyMappings[i].keysym) == 0) {
            return keyMappings[i].value;
        }
    }
    return keysym;
}
