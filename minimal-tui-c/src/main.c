#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <libgen.h>
#include <stdio.h>
#include <unistd.h>
#define MAX_FILES 1024
#define MAX_PATH 512
#define MAX_NAME 256

typedef struct {
    char name[MAX_NAME];
    char path[MAX_PATH];
    int is_dir;
    unsigned long size;
} FileEntry;

typedef struct {
    FileEntry files[MAX_FILES];
    int count;
    int selected;
    char current_dir[MAX_PATH];
    char status[MAX_NAME];
} AppState;

// Sort files (directories first, then alphabetically)
void sort_files(FileEntry *files, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            int swap = 0;
            
            if (files[j].is_dir != files[j + 1].is_dir) {
                swap = files[j].is_dir < files[j + 1].is_dir;
            } else {
                swap = strcmp(files[j].name, files[j + 1].name) > 0;
            }

            if (swap) {
                FileEntry tmp = files[j];
                files[j] = files[j + 1];
                files[j + 1] = tmp;
            }
        }
    }
}

// Load directory contents
void load_directory(AppState *app) {
    DIR *dir = opendir(app->current_dir);
    if (!dir) {
        snprintf(app->status, MAX_NAME, "Cannot open directory");
        return;
    }

    app->count = 0;
    app->selected = 0;
    struct dirent *entry;

    // Add parent directory
    if (strcmp(app->current_dir, "/") != 0) {
        strcpy(app->files[app->count].name, "..");
        char parent[MAX_PATH];
        strcpy(parent, app->current_dir);
        char *p = strrchr(parent, '/');
        if (p != parent) {
            *p = '\0';
        } else {
            strcpy(parent, "/");
        }
        strcpy(app->files[app->count].path, parent);
        app->files[app->count].is_dir = 1;
        app->files[app->count].size = 0;
        app->count++;
    }

    // Read directory entries
    while ((entry = readdir(dir)) && app->count < MAX_FILES) {
        if (entry->d_name[0] == '.') continue;

        struct stat st;
        char full_path[MAX_PATH];
        snprintf(full_path, MAX_PATH, "%s/%s", app->current_dir, entry->d_name);
        
        if (stat(full_path, &st) == -1) continue;

        strcpy(app->files[app->count].name, entry->d_name);
        strcpy(app->files[app->count].path, full_path);
        app->files[app->count].is_dir = S_ISDIR(st.st_mode);
        app->files[app->count].size = st.st_size;
        app->count++;
    }

    closedir(dir);
    sort_files(app->files, app->count);
    snprintf(app->status, MAX_NAME, "📁 %s (%d items)", app->current_dir, app->count);
}

// Format file size
void format_size(unsigned long bytes, char *buf, int buflen) {
    const char *units[] = {"B", "KB", "MB", "GB"};
    double size = bytes;
    int unit = 0;

    while (size >= 1024 && unit < 3) {
        size /= 1024;
        unit++;
    }

    snprintf(buf, buflen, "%.1f %s", size, units[unit]);
}

// Draw UI
void draw_ui(AppState *app) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    clear();

    // Header
    attron(COLOR_PAIR(1) | A_BOLD);
    mvprintw(0, (max_x - 25) / 2, "📂 Minimal TUI File Manager");
    attroff(COLOR_PAIR(1) | A_BOLD);

    // File list
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(1, 1, "Files");
    attroff(COLOR_PAIR(2) | A_BOLD);

    for (int i = 0; i < app->count && (i + 2) < max_y - 4; i++) {
        FileEntry *file = &app->files[i];
        char size_str[64] = "";

        if (!file->is_dir) {
            format_size(file->size, size_str, sizeof(size_str));
        }

        char icon = file->is_dir ? '📁' : '📄';

        if (i == app->selected) {
            attron(COLOR_PAIR(3) | A_BOLD);
            mvprintw(i + 2, 1, "%c %s %s", icon, file->name, size_str);
            attroff(COLOR_PAIR(3) | A_BOLD);
        } else {
            mvprintw(i + 2, 1, "%c %s %s", icon, file->name, size_str);
        }
    }

    // Info panel (bottom)
    int info_y = max_y - 3;
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(info_y, 1, "Info");
    attroff(COLOR_PAIR(2) | A_BOLD);

    if (app->selected < app->count) {
        FileEntry *sel = &app->files[app->selected];
        char size_str[64] = "";

        if (sel->is_dir) {
            strcpy(size_str, "[DIR]");
        } else {
            format_size(sel->size, size_str, sizeof(size_str));
        }

        attron(COLOR_PAIR(4));
        mvprintw(info_y + 1, 1, "Name: %-50s", sel->name);
        mvprintw(info_y + 2, 1, "Size: %-50s", size_str);
        attroff(COLOR_PAIR(4));
    }

    // Status bar
    attron(COLOR_PAIR(5));
    mvprintw(max_y - 1, 1, "%-*s", max_x - 2, app->status);
    attroff(COLOR_PAIR(5));

    // Help
    attron(COLOR_PAIR(2));
    mvprintw(max_y - 1, max_x - 30, "[↑↓ j/k] [Enter] [q]");
    attroff(COLOR_PAIR(2));

    refresh();
}

// Move selection up
void move_up(AppState *app) {
    if (app->selected > 0) {
        app->selected--;
    }
}

// Move selection down
void move_down(AppState *app) {
    if (app->selected < app->count - 1) {
        app->selected++;
    }
}

// Enter directory
void enter_directory(AppState *app) {
    if (app->selected < app->count) {
        if (app->files[app->selected].is_dir) {
            strcpy(app->current_dir, app->files[app->selected].path);
            load_directory(app);
        }
    }
}

int main(int argc, char *argv[]) {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    // Initialize colors
    if (has_colors()) {
        start_color();
        use_default_colors();
        
        // Color pairs: (foreground, background)
        init_pair(1, COLOR_CYAN, -1);      // Header
        init_pair(2, COLOR_GREEN, -1);     // Labels
        init_pair(3, COLOR_BLACK, COLOR_WHITE); // Selected
        init_pair(4, COLOR_YELLOW, -1);    // Info text
        init_pair(5, COLOR_BLACK, COLOR_CYAN);  // Status
    }

    // Initialize app
    AppState app;
    getcwd(app.current_dir, MAX_PATH);
    load_directory(&app);

    // Main loop
    int running = 1;
    while (running) {
        draw_ui(&app);
        
        int ch = getch();

        switch (ch) {
            case 'q':
            case 27:  // ESC
                running = 0;
                break;
            case KEY_UP:
            case 'k':
                move_up(&app);
                break;
            case KEY_DOWN:
            case 'j':
                move_down(&app);
                break;
            case '\n':
            case KEY_ENTER:
                enter_directory(&app);
                break;
            default:
                break;
        }
    }

    // Cleanup
    endwin();
    return 0;
}

