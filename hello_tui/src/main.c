#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#include <unistd.h>

void print_hello() {
    printf("Hello, World!\n");
}

void tui_mode() {
    initscr();
    clear();
    
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    
    // Center the text
    int hello_y = max_y / 2;
    int hello_x = (max_x - 14) / 2;
    
    mvprintw(hello_y, hello_x, "Hello, World!");
    mvprintw(hello_y + 2, hello_x - 5, "Press 'q' to quit");
    
    refresh();
    
    // Wait for 'q' key
    while (1) {
        int ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        }
    }
    
    endwin();
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "--tui") == 0) {
        tui_mode();
    } else {
        print_hello();
    }
    return 0;
}

