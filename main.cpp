#include <gtk/gtk.h>

// Callback function for the "activate" signal
static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *label;

    // Create a new application window
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK 4.0 Hello World");
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);

    // Create a centered label
    label = gtk_label_new(NULL);
    gtk_label_set_markup(GTK_LABEL(label), "<span font='20'>Don't kys </span>");
    gtk_label_set_xalign(GTK_LABEL(label), 0.5);
    gtk_label_set_yalign(GTK_LABEL(label), 0.5);

    // Add label to window and show
    gtk_window_set_child(GTK_WINDOW(window), label);
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    // Create new GTK application
    app = gtk_application_new("com.example.hellogtk", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    // Run the application
    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}

//to compile:
//g++ $(pkg-config --cflags gtk4) main.cpp -o gtkapp $(pkg-config --libs gtk4)

//to run:
//./gtkapp
