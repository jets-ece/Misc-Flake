#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gdk-pixbuf/gdk-pixbuf.h>

#define WINDOW_WIDTH 350
#define WINDOW_HEIGHT 500
#define MAX_LINE 256

typedef struct {
    char os[MAX_LINE];
    char kernel[MAX_LINE];
    char hostname[MAX_LINE];
    char cpu[MAX_LINE];
    char gpu[MAX_LINE];
    char memory[MAX_LINE];
    char disk[MAX_LINE];
    char uptime[MAX_LINE];
} SystemInfo;

// Parse fastfetch output
void parse_fastfetch(SystemInfo *info) {
    memset(info, 0, sizeof(SystemInfo));
    strcpy(info->os, "Linux");
    strcpy(info->kernel, "Kernel");
    strcpy(info->hostname, "Computer");
    strcpy(info->cpu, "CPU");
    strcpy(info->gpu, "GPU");
    strcpy(info->memory, "RAM");
    strcpy(info->disk, "Disk");
    strcpy(info->uptime, "Uptime");

    FILE *fp = popen("fastfetch --json 2>/dev/null || echo '{}'", "r");
    if (!fp) {
        strcpy(info->os, "Failed to run fastfetch");
        return;
    }

    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp)) {
        // Parse JSON-like output from fastfetch
        // For simpler parsing, we'll use the default text format
    }
    pclose(fp);

    // Fallback: Run fastfetch with text output and parse it
    fp = popen("fastfetch 2>/dev/null", "r");
    if (!fp) return;

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "OS") && !strstr(info->os, "Linux")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->os);
        } else if (strstr(line, "Kernel")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->kernel);
        } else if (strstr(line, "Host")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->hostname);
        } else if (strstr(line, "CPU")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->cpu);
        } else if (strstr(line, "GPU")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->gpu);
        } else if (strstr(line, "Memory")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->memory);
        } else if (strstr(line, "Disk")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->disk);
        } else if (strstr(line, "Uptime")) {
            sscanf(line, "%*[^:]: %255[^\n]", info->uptime);
        }
    }
    pclose(fp);
}

// Create a laptop placeholder using cairo drawing
GdkPixbuf *create_laptop_pixbuf(int width, int height) {
    GdkPixbuf *pixbuf = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, width, height);
    guchar *pixels = gdk_pixbuf_get_pixels(pixbuf);
    int rowstride = gdk_pixbuf_get_rowstride(pixbuf);

    // Fill with light background
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            guchar *p = pixels + i * rowstride + j * 4;
            p[0] = 240;  // R
            p[1] = 240;  // G
            p[2] = 240;  // B
            p[3] = 255;  // A
        }
    }

    return pixbuf;
}

static gboolean on_drawing_area_draw(GtkWidget *widget, cairo_t *cr, gpointer data) {
    GtkAllocation allocation;
    gtk_widget_get_allocation(widget, &allocation);

    int width = allocation.width;
    int height = allocation.height;
    int laptop_width = width * 0.7;
    int laptop_height = height * 0.6;
    int x = (width - laptop_width) / 2;
    int y = (height - laptop_height) / 2;

    // Background
    cairo_set_source_rgb(cr, 0.94, 0.94, 0.94);
    cairo_paint(cr);

    // Laptop screen border
    cairo_set_source_rgb(cr, 0.2, 0.2, 0.2);
    cairo_set_line_width(cr, 3);
    cairo_rectangle(cr, x, y, laptop_width, laptop_height * 0.75);
    cairo_stroke(cr);

    // Laptop screen (blue background)
    cairo_set_source_rgb(cr, 0.2, 0.6, 0.9);
    cairo_rectangle(cr, x + 3, y + 3, laptop_width - 6, laptop_height * 0.75 - 6);
    cairo_fill(cr);

    // Laptop base
    cairo_set_source_rgb(cr, 0.3, 0.3, 0.3);
    cairo_rectangle(cr, x - 5, y + laptop_height * 0.75, laptop_width + 10, laptop_height * 0.25);
    cairo_fill(cr);

    // Keyboard detail
    cairo_set_source_rgb(cr, 0.2, 0.2, 0.2);
    cairo_rectangle(cr, x + 10, y + laptop_height * 0.8, laptop_width - 20, laptop_height * 0.15);
    cairo_fill(cr);

    return FALSE;
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    // Create window
    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "About This Computer");
    gtk_window_set_default_size(GTK_WINDOW(window), WINDOW_WIDTH, WINDOW_HEIGHT);
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);

    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    // Parse system info
    SystemInfo info;
    parse_fastfetch(&info);

    // Main container
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    // Drawing area for laptop image
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, WINDOW_WIDTH - 40, 150);
    g_signal_connect(G_OBJECT(drawing_area), "draw", G_CALLBACK(on_drawing_area_draw), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), drawing_area, FALSE, FALSE, 0);

    // System name label
    GtkWidget *name_label = gtk_label_new(info.hostname);
    PangoAttrList *attr_list = pango_attr_list_new();
    PangoAttribute *size_attr = pango_attr_size_new(18 * 1024);
    pango_attr_list_insert(attr_list, size_attr);
    PangoAttribute *weight_attr = pango_attr_weight_new(PANGO_WEIGHT_BOLD);
    pango_attr_list_insert(attr_list, weight_attr);
    gtk_label_set_attributes(GTK_LABEL(name_label), attr_list);
    pango_attr_list_unref(attr_list);
    gtk_box_pack_start(GTK_BOX(vbox), name_label, FALSE, FALSE, 0);

    // OS info label
    char os_text[MAX_LINE * 2];
    snprintf(os_text, sizeof(os_text), "%s", info.os);
    GtkWidget *os_label = gtk_label_new(os_text);
    gtk_label_set_line_wrap(GTK_LABEL(os_label), TRUE);
    gtk_box_pack_start(GTK_BOX(vbox), os_label, FALSE, FALSE, 0);

    // Specs in a grid
    GtkWidget *specs_grid = gtk_grid_new();
    gtk_grid_set_column_spacing(GTK_GRID(specs_grid), 10);
    gtk_grid_set_row_spacing(GTK_GRID(specs_grid), 8);

    // Add specs
    const char *spec_labels[] = {"Kernel", "CPU", "Memory", "GPU", "Disk", "Uptime"};
    const char *spec_values[] = {info.kernel, info.cpu, info.memory, info.gpu, info.disk, info.uptime};

    for (int i = 0; i < 6; i++) {
        GtkWidget *label = gtk_label_new(spec_labels[i]);
        gtk_label_set_xalign(GTK_LABEL(label), 1.0);
        gtk_widget_set_halign(label, GTK_ALIGN_END);
        gtk_grid_attach(GTK_GRID(specs_grid), label, 0, i, 1, 1);

        GtkWidget *value = gtk_label_new(spec_values[i]);
        gtk_label_set_selectable(GTK_LABEL(value), TRUE);
        gtk_label_set_xalign(GTK_LABEL(value), 0.0);
        gtk_widget_set_halign(value, GTK_ALIGN_START);
        gtk_grid_attach(GTK_GRID(specs_grid), value, 1, i, 1, 1);
    }

    gtk_box_pack_start(GTK_BOX(vbox), specs_grid, FALSE, FALSE, 0);

    // More info button
    GtkWidget *button = gtk_button_new_with_label("More Info...");
    g_signal_connect(button, "clicked", G_CALLBACK(gtk_main_quit), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), button, FALSE, FALSE, 10);

    // Footer
    GtkWidget *footer = gtk_label_new("© 2024 System Information");
    gtk_label_set_markup(GTK_LABEL(footer), "<small><i>© 2024 System Information</i></small>");
    gtk_box_pack_end(GTK_BOX(vbox), footer, FALSE, FALSE, 0);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}

