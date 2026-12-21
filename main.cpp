#include <stdio.h>
#include <string.h>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>
#include "win_input.h"
#include "settings.h"

typedef struct {
    int x;
    int y;
    int hp;
    char glyph[8];
} Player;

static void draw_map(HANDLE out, COORD origin, const Player *p,
                     const std::vector<std::string> &map) {
    SetConsoleCursorPosition(out, origin);

    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            if (x == p->x && y == p->y) {
                printf("%s", p->glyph);
            } else {
                putchar(map[y][x]);
            }
        }
        printf("\n");
    }
    fflush(stdout);
}

static void get_coords(const Player *p, int coords[2]) {
    if (!coords) return;
    coords[0] = p->x;
    coords[1] = p->y;
}

int main(void) {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    printf("Use arrow keys to move, 'escape' to quit...\n");
    fflush(stdout);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    COORD origin = {0, 1};
    if (GetConsoleScreenBufferInfo(out, &csbi)) {
        origin = csbi.dwCursorPosition;
    }

    // Setting up Player
    Player p;
    p.hp = PLAYER_MAX_HEALTH;
    p.x = 0;
    p.y = 0;
    snprintf(p.glyph, sizeof(p.glyph), "%s", PLAYER_GLYPH);

    std::ifstream file("map.txt");
    if (!file) {
        fprintf(stderr, "Failed to open map.txt\n");
        return 1;
    }

    std::vector<std::string> map;
    std::string row;
    while (std::getline(file, row)) {
        if (!row.empty() && row.back() == '\r') {
            row.pop_back();
        }
        if (row.empty()) {
            fprintf(stderr, "map.txt contains an empty row\n");
            return 1;
        }
        if (!map.empty() && row.size() != map[0].size()) {
            fprintf(stderr, "map.txt rows must all have the same width\n");
            return 1;
        }
        map.push_back(row);
    }

    if (map.empty()) {
        fprintf(stderr, "map.txt is empty\n");
        return 1;
    }

    // init map and setup spawn
    bool found_start = false;
    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            if (map[y][x] == '0') {
                map[y][x] = EMPTY_GLYPH[0];
            } else if (map[y][x] == '1' && !found_start) {
                p.x = static_cast<int>(x);
                p.y = static_cast<int>(y);
                map[y][x] = EMPTY_GLYPH[0];
                found_start = true;
            }
        }
    }

    // init draw map
    draw_map(out, origin, &p, map);

    for (;;) {
        int key = win_read_key();
        int moved = 0;
        int next_x = p.x;
        int next_y = p.y;

        switch (key) {
            case KEY_NONE:
                break;
            case KEY_UP:
                next_y--;
                break;
            case KEY_DOWN:
                next_y++;
                break;
            case KEY_LEFT:
                next_x--;
                break;
            case KEY_RIGHT:
                next_x++;
                break;
            case KEY_SPACE:
                // add interaction later
                break;
            case KEY_ESCAPE:
                printf("\n");
                printf("Thank you for playing!\n");
                return 0;
            default:
                break;
        }

        if (next_x >= 0 && next_y >= 0 &&
            // check if we dont want to go out of the map
            static_cast<size_t>(next_y) < map.size() &&
            static_cast<size_t>(next_x) < map[next_y].size() &&
            // check if glyph is one that we can pass through [empty]
            map[next_y][next_x] == EMPTY_GLYPH[0]) {
            // move
            moved = next_x != p.x || next_y != p.y;
            p.x = next_x;
            p.y = next_y;
        }

        if (moved) {
            draw_map(out, origin, &p, map);
        }
    }

    return 0;
}