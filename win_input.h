#ifndef WIN_INPUT_H
#define WIN_INPUT_H

#ifndef _WIN32
#error "win_input.h is for Windows only."
#endif

#include <conio.h>

typedef enum {
    KEY_NONE = -1,
    KEY_UP = 256,
    KEY_DOWN,
    KEY_LEFT,
    KEY_RIGHT,
    KEY_UNKNOWN,
    KEY_SPACE,
    KEY_ESCAPE = 27
} KeyCode;

static inline int win_read_key(void) {
    if (!_kbhit()) {
        return KEY_NONE;
    }

    int ch = _getch();
    if (ch == 0 || ch == 0xE0) {
        int code = _getch();
        switch (code) {
            case 72: return KEY_UP;
            case 80: return KEY_DOWN;
            case 75: return KEY_LEFT;
            case 77: return KEY_RIGHT;
            case 32: return KEY_SPACE;
            case 27: return KEY_ESCAPE;
            default: return KEY_UNKNOWN;
        }
    }

    return ch;
}

#endif /* WIN_INPUT_H */