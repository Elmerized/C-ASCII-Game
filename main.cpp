#include <stdio.h>
#include <windows.h>
#include "win_input.h"


int main(void) {
    printf("Use arrows or 'escape' to quit...\n");

    // for (;;) {
    //     int key = win_read_key();
    //     switch (key) {
    //         case KEY_NONE:
    //             Sleep(16);
    //             break;
    //         case KEY_UP:
    //             printf("UP\n");
    //             break;
    //         case KEY_DOWN:
    //             printf("DOWN\n");
    //             break;
    //         case KEY_LEFT:
    //             printf("LEFT\n");
    //             break;
    //         case KEY_RIGHT:
    //             printf("RIGHT\n");
    //             break;
    //         case 27:  // Escape key':
    //             return 0;
    //         default:
    //             if (key >= 32 && key < 127) {
    //                 printf("Char: '%c'\n", (char)key);
    //             } else {
    //                 printf("Code: %d\n", key);
    //             }
    //             break;
    //     }
    // }

    char str[] = "█";

    int arr[] = {0,0,0,1,0,0,0};


    int n = sizeof(arr) / sizeof(arr[0]);
    for (int i = 0; i < n; i++) {

        if (arr[i] == 1) {
            printf("%s", str);
        } else {
            printf(" ");
        }
    }


    for (;;) {
        int key = win_read_key();
        switch (key) {
            case KEY_NONE:
                Sleep(16);
                break;
            case KEY_UP:
                printf("UP\n");
                break;
            case KEY_DOWN:
                printf("DOWN\n");
                break;
            case KEY_LEFT:
                printf("LEFT\n");
                break;
            case KEY_RIGHT:
                printf("RIGHT\n");
                break;
            case 27:  // Escape key':
                return 0;
            default:
                if (key >= 32 && key < 127) {
                    printf("Char: '%c'\n", (char)key);
                } else {
                    printf("Code: %d\n", key);
                }
                break;
        }
    }

    
    return 0;
}