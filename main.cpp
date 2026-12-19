#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "win_input.h"
#include "settings.h"

#define MAP_W 7
#define MAP_H 5

typedef struct {
    int x;
    int y;
    int hp;
    char glyph[8];
} Player;

static void draw_map(HANDLE out, COORD origin, const Player *p) {
    SetConsoleCursorPosition(out, origin);

    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x == p->x && y == p->y) {
                printf("%s", p->glyph);
            } else {
                printf(".");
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
    // Draw Player glyph on map
    snprintf(p.glyph, sizeof(p.glyph), "%s", PLAYER_GLYPH);

    // int map[MAP_H][MAP_W] = {
    //     {1, 0, 0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0, 0, 0},
    //     {0, 0, 0, 0, 0, 0, 0}
    // };
    // example map
    // read file map.txt and fill map array with 1s and 0s
    FILE *fp = fopen("map.txt", "r");
    int ch;
    if (!fp) {
        fprintf(stderr, "Failed to open map.txt\n");
        return 1;
    }
    int map[MAP_H][MAP_W] = {0};
    int count = 0;

    while (count < MAP_H * MAP_W && (ch = fgetc(fp)) != EOF) {
        if (ch == '\r' || ch == '\n') {
            continue;
        }
        if (ch == '0' || ch == '1') {
            int y = count / MAP_W;
            int x = count % MAP_W;
            map[y][x] = ch - '0';
            count++;
        } else {
            fprintf(stderr, "Invalid character '%c' in map.txt\n", ch);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);


    // Check if there are enough tiles in the map, delete this later
    if (count < MAP_H * MAP_W) {
        fprintf(stderr, "map.txt is too short (%d/%d tiles)\n", count, MAP_H * MAP_W);
        return 1;
    }

    for (int y = 0; y < MAP_H; y++) {
        int found = 0;
        for (int x = 0; x < MAP_W; x++) {
            if (map[y][x] == 1) {
                p.x = x;
                p.y = y;
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }

    draw_map(out, origin, &p);

    for (;;) {
        int key = win_read_key();
        int moved = 0;

        switch (key) {
            case KEY_NONE:
                Sleep(16);
                break;
            case KEY_UP:
                if (p.y > 0) {
                    p.y--;
                    moved = 1;
                }
                break;
            case KEY_DOWN:
                if (p.y < MAP_H - 1) {
                    p.y++;
                    moved = 1;
                }
                break;
            case KEY_LEFT:
                if (p.x > 0) {
                    p.x--;
                    moved = 1;
                }
                break;
            case KEY_RIGHT:
                if (p.x < MAP_W - 1) {
                    p.x++;
                    moved = 1;
                }
                break;
            case KEY_SPACE:
                // add interaction later
                break;
            case KEY_ESCAPE: // Escape key
                printf("\n");
                printf("Thank you for playing!\n");
                return 0;
            default:
                break;
        }

        if (moved) {
            draw_map(out, origin, &p);
        }
    }

    return 0;
}