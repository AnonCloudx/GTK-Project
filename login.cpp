#include <gtk/gtk.h>
#include <gtk/gtkentry.h>
#include <gdk-pixbuf/gdk-pixbuf.h>
#include <fstream>
#include <sstream>
#include <string>
#include <cairo.h>
#include <cmath>
#include <cstring>  // for strcmp


struct LoginWidgets {
   GtkWidget *username_entry;
   GtkWidget *password_entry;
   GtkWidget *dialog;
};


// ======= Globals =======
GtkWidget *main_menu_window = NULL;
GtkWidget *text_view;
GtkTextBuffer *text_buffer;
GdkPixbuf *current_pixbuf = nullptr;
GtkWidget *image_widget;
GtkWidget *text_window;
GtkWidget *image_window;
GtkWidget *edit_window;
GtkWidget *cake_window;


std::string saved_username = "StefAndKairi";
std::string saved_password = "275Final";


// Forward declarations
void open_text_viewer_window();
void open_image_viewer_window();
void open_edit_login_window();
void open_cake_window();
void show_main_menu(GtkApplication *app);


// ======= Menu Buttons =======
void on_open_text_viewer(GtkButton*, gpointer) { open_text_viewer_window(); }
void on_open_image_viewer(GtkButton*, gpointer) { open_image_viewer_window(); }
void on_open_edit_login(GtkButton*, gpointer) { open_edit_login_window(); }
void on_open_cake_window(GtkButton*, gpointer) { open_cake_window(); }


void show_main_menu(GtkApplication *app) {
   g_print("Creating main menu window\n");


   // Create a window that's properly associated with the application
   main_menu_window = gtk_application_window_new(app);
   gtk_window_set_title(GTK_WINDOW(main_menu_window), "Main Menu");
   gtk_window_set_default_size(GTK_WINDOW(main_menu_window), 300, 200);


   GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
   gtk_widget_set_margin_top(vbox, 15);
   gtk_widget_set_margin_bottom(vbox, 15);
   gtk_widget_set_margin_start(vbox, 15);
   gtk_widget_set_margin_end(vbox, 15);


   GtkWidget *btn_text = gtk_button_new_with_label("Open Text Viewer");
   GtkWidget *btn_image = gtk_button_new_with_label("Open Image Viewer");
   GtkWidget *btn_edit = gtk_button_new_with_label("Edit Login Info");
   GtkWidget *btn_cake = gtk_button_new_with_label("Draw Cake");


   g_signal_connect(btn_text, "clicked", G_CALLBACK(on_open_text_viewer), NULL);
   g_signal_connect(btn_image, "clicked", G_CALLBACK(on_open_image_viewer), NULL);
   g_signal_connect(btn_edit, "clicked", G_CALLBACK(on_open_edit_login), NULL);
   g_signal_connect(btn_cake, "clicked", G_CALLBACK(on_open_cake_window), NULL);


   gtk_box_append(GTK_BOX(vbox), btn_text);
   gtk_box_append(GTK_BOX(vbox), btn_image);
   gtk_box_append(GTK_BOX(vbox), btn_edit);
   gtk_box_append(GTK_BOX(vbox), btn_cake);


   gtk_window_set_child(GTK_WINDOW(main_menu_window), vbox);


   // Present the window to make it visible
   gtk_window_present(GTK_WINDOW(main_menu_window));
   g_print("Main menu window presented\n");
}


// ======= Login System =======
bool validate_credentials(const char *username, const char *password) {
   return username == saved_username && password == saved_password;
}


void on_login_clicked(GtkButton *, gpointer user_data) {
   LoginWidgets *widgets = (LoginWidgets *)user_data;


   const char *u = gtk_editable_get_text(GTK_EDITABLE(widgets->username_entry));
   const char *p = gtk_editable_get_text(GTK_EDITABLE(widgets->password_entry));


   g_print("Entered username: %s\n", u);
   g_print("Entered password: %s\n", p);


   if (u == saved_username && p == saved_password) {
       g_print("✅ Credentials valid!\n");
       GtkApplication *app = gtk_window_get_application(GTK_WINDOW(widgets->dialog));


       // Show main menu first
       show_main_menu(app);


       // Then destroy login window
       gtk_window_destroy(GTK_WINDOW(widgets->dialog));
   } else {
       g_print("❌ Invalid login\n");
       GtkWidget *err_win = gtk_window_new();
       gtk_window_set_title(GTK_WINDOW(err_win), "Login Failed");
       gtk_window_set_default_size(GTK_WINDOW(err_win), 300, 100);
       gtk_window_set_transient_for(GTK_WINDOW(err_win), GTK_WINDOW(widgets->dialog));
       gtk_window_set_modal(GTK_WINDOW(err_win), TRUE);


       GtkWidget *label = gtk_label_new("Incorrect username or password.");
       gtk_window_set_child(GTK_WINDOW(err_win), label);
       gtk_widget_set_visible(err_win, TRUE);
   }
}

void on_show_password_toggled(GtkCheckButton *check_button, gpointer user_data) {
    GtkEntry *pass_entry = GTK_ENTRY(user_data);
    gboolean active = gtk_check_button_get_active(check_button);
    gtk_entry_set_visibility(pass_entry, active);
}

void show_login_dialog(GtkApplication *app) {
    GtkWidget *dialog = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(dialog), "Login");
    gtk_window_set_default_size(GTK_WINDOW(dialog), 300, 200);

    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
    gtk_widget_set_margin_top(grid, 10);
    gtk_widget_set_margin_bottom(grid, 10);
    gtk_widget_set_margin_start(grid, 10);
    gtk_widget_set_margin_end(grid, 10);

    GtkWidget *user_entry = gtk_entry_new();
    GtkWidget *pass_entry = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(user_entry), "Username");
    gtk_entry_set_placeholder_text(GTK_ENTRY(pass_entry), "Password");
    gtk_entry_set_visibility(GTK_ENTRY(pass_entry), FALSE);

    GtkWidget *show_pass_check = gtk_check_button_new_with_label("Show Password");
    g_signal_connect(show_pass_check, "toggled", G_CALLBACK(on_show_password_toggled), pass_entry);

    GtkWidget *login_btn = gtk_button_new_with_label("Login");

    // Allocate and assign widgets
    LoginWidgets *widgets = g_new(LoginWidgets, 1);
    widgets->username_entry = user_entry;
    widgets->password_entry = pass_entry;
    widgets->dialog = dialog;

    // Connect button to login handler
    g_signal_connect(login_btn, "clicked", G_CALLBACK(on_login_clicked), widgets);

    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Username:"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), user_entry, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), gtk_label_new("Password:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), pass_entry, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), show_pass_check, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grid), login_btn, 0, 3, 2, 1);

    gtk_window_set_child(GTK_WINDOW(dialog), grid);
    gtk_widget_set_visible(dialog, TRUE);
}

// ======= Text Viewer =======
void highlight_text(const std::string &word) {
   GtkTextIter start, end, match_start, match_end;
   gtk_text_buffer_get_start_iter(text_buffer, &start);
   gtk_text_buffer_get_end_iter(text_buffer, &end);


   // Clear previous highlights
   gtk_text_buffer_remove_tag_by_name(text_buffer, "highlight", &start, &end);


   while (gtk_text_iter_forward_search(&start, word.c_str(), GTK_TEXT_SEARCH_TEXT_ONLY, &match_start, &match_end, NULL)) {
       gtk_text_buffer_apply_tag_by_name(text_buffer, "highlight", &match_start, &match_end);
       start = match_end;
   }
}


void on_search_clicked(GtkButton *button, gpointer entry_ptr) {
   GtkEntry *entry = GTK_ENTRY(entry_ptr);
   const char *word = gtk_editable_get_text(GTK_EDITABLE(entry));
   highlight_text(word);
}


void on_open_text_file(GtkButton *, gpointer) {
   GtkFileDialog *dialog = gtk_file_dialog_new();
   gtk_file_dialog_open(dialog, GTK_WINDOW(text_window), NULL,
       [](GObject *src, GAsyncResult *res, gpointer) {
           GFile *file = gtk_file_dialog_open_finish(GTK_FILE_DIALOG(src), res, NULL);
           if (!file) return;


           char *path = g_file_get_path(file);
           std::ifstream in(path);
           std::stringstream buf;
           buf << in.rdbuf();
           in.close();
           g_free(path);
           gtk_text_buffer_set_text(text_buffer, buf.str().c_str(), -1);
       }, NULL);
}


void open_text_viewer_window() {
   text_window = gtk_window_new();
   gtk_window_set_title(GTK_WINDOW(text_window), "Text Viewer");
   gtk_window_set_default_size(GTK_WINDOW(text_window), 600, 400);


   GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
   GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
   GtkWidget *search_entry = gtk_entry_new();
   GtkWidget *search_button = gtk_button_new_with_label("Search");
   GtkWidget *open_button = gtk_button_new_with_label("Open File");


   text_view = gtk_text_view_new();
   text_buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
   gtk_text_buffer_create_tag(text_buffer, "highlight", "background", "yellow", NULL);


   GtkWidget *scroll = gtk_scrolled_window_new();
   gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scroll), text_view);
   gtk_widget_set_hexpand(scroll, TRUE);
   gtk_widget_set_vexpand(scroll, TRUE);


   g_signal_connect(search_button, "clicked", G_CALLBACK(on_search_clicked), search_entry);
   g_signal_connect(open_button, "clicked", G_CALLBACK(on_open_text_file), NULL);


   gtk_box_append(GTK_BOX(hbox), open_button);
   gtk_box_append(GTK_BOX(hbox), search_entry);
   gtk_box_append(GTK_BOX(hbox), search_button);
   gtk_box_append(GTK_BOX(vbox), hbox);
   gtk_box_append(GTK_BOX(vbox), scroll);
   gtk_window_set_child(GTK_WINDOW(text_window), vbox);
   gtk_widget_set_visible(text_window, TRUE);
}


// ======= Image Viewer =======
void on_open_image(GtkButton *, gpointer) {
   GtkFileDialog *dialog = gtk_file_dialog_new();
   gtk_file_dialog_open(dialog, GTK_WINDOW(image_window), NULL,
       [](GObject *src, GAsyncResult *res, gpointer) {
           GFile *file = gtk_file_dialog_open_finish(GTK_FILE_DIALOG(src), res, NULL);
           if (!file) return;


           char *path = g_file_get_path(file);
           GError *error = NULL;
           GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(path, &error);


           if (pixbuf) {
               if (current_pixbuf) g_object_unref(current_pixbuf);
               current_pixbuf = pixbuf;
               GdkTexture *texture = gdk_texture_new_for_pixbuf(current_pixbuf);
               gtk_picture_set_paintable(GTK_PICTURE(image_widget), GDK_PAINTABLE(texture));
           } else {
               g_printerr("Error loading image: %s\n", error->message);
               g_error_free(error);
           }
           g_free(path);
       }, NULL);
}


void on_rotate_image(GtkButton *, gpointer) {
   if (current_pixbuf) {
       GdkPixbuf *rotated = gdk_pixbuf_rotate_simple(current_pixbuf, GDK_PIXBUF_ROTATE_CLOCKWISE);
       if (rotated) {
           g_object_unref(current_pixbuf);
           current_pixbuf = rotated;
           GdkTexture *texture = gdk_texture_new_for_pixbuf(current_pixbuf);
           gtk_picture_set_paintable(GTK_PICTURE(image_widget), GDK_PAINTABLE(texture));
       }
   }
}


void open_image_viewer_window() {
   image_window = gtk_window_new();
   gtk_window_set_title(GTK_WINDOW(image_window), "Image Viewer");
   gtk_window_set_default_size(GTK_WINDOW(image_window), 600, 400);


   GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
   image_widget = gtk_picture_new();
   gtk_widget_set_vexpand(image_widget, TRUE);
   gtk_box_append(GTK_BOX(vbox), image_widget);


   GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);
   GtkWidget *open_btn = gtk_button_new_with_label("Open Image");
   GtkWidget *rotate_btn = gtk_button_new_with_label("Rotate");


   g_signal_connect(open_btn, "clicked", G_CALLBACK(on_open_image), NULL);
   g_signal_connect(rotate_btn, "clicked", G_CALLBACK(on_rotate_image), NULL);


   gtk_box_append(GTK_BOX(hbox), open_btn);
   gtk_box_append(GTK_BOX(hbox), rotate_btn);
   gtk_box_append(GTK_BOX(vbox), hbox);
   gtk_window_set_child(GTK_WINDOW(image_window), vbox);
   gtk_widget_set_visible(image_window, TRUE);
}


// ======= Edit Login Info =======
void on_save_credentials(GtkButton *button, gpointer user_data) {
   LoginWidgets *widgets = (LoginWidgets *)user_data;


   const char *new_user = gtk_editable_get_text(GTK_EDITABLE(widgets->username_entry));
   const char *new_pass = gtk_editable_get_text(GTK_EDITABLE(widgets->password_entry));


   saved_username = new_user;
   saved_password = new_pass;


   g_print("Login credentials updated - Username: %s, Password: %s\n",
           saved_username.c_str(), saved_password.c_str());


   GtkWidget *info_dialog = gtk_window_new();
   gtk_window_set_title(GTK_WINDOW(info_dialog), "Success");
   gtk_window_set_default_size(GTK_WINDOW(info_dialog), 200, 100);
   gtk_window_set_transient_for(GTK_WINDOW(info_dialog), GTK_WINDOW(widgets->dialog));
   gtk_window_set_modal(GTK_WINDOW(info_dialog), TRUE);


   GtkWidget *label = gtk_label_new("Login credentials updated successfully.");
   gtk_window_set_child(GTK_WINDOW(info_dialog), label);
   gtk_widget_set_visible(info_dialog, TRUE);
}


void open_edit_login_window() {
   edit_window = gtk_window_new();
   gtk_window_set_title(GTK_WINDOW(edit_window), "Edit Login Info");
   gtk_window_set_default_size(GTK_WINDOW(edit_window), 300, 150);


   GtkWidget *grid = gtk_grid_new();
   gtk_grid_set_row_spacing(GTK_GRID(grid), 10);
   gtk_grid_set_column_spacing(GTK_GRID(grid), 10);
   gtk_widget_set_margin_top(grid, 10);
   gtk_widget_set_margin_bottom(grid, 10);
   gtk_widget_set_margin_start(grid, 10);
   gtk_widget_set_margin_end(grid, 10);


   GtkWidget *user_entry = gtk_entry_new();
   GtkWidget *pass_entry = gtk_entry_new();
   gtk_entry_set_placeholder_text(GTK_ENTRY(user_entry), "New Username");
   gtk_entry_set_placeholder_text(GTK_ENTRY(pass_entry), "New Password");
   gtk_entry_set_visibility(GTK_ENTRY(pass_entry), FALSE);


   // Set current values
   gtk_editable_set_text(GTK_EDITABLE(user_entry), saved_username.c_str());
   gtk_editable_set_text(GTK_EDITABLE(pass_entry), saved_password.c_str());


   GtkWidget *save_btn = gtk_button_new_with_label("Save");


   // Create LoginWidgets struct for the callback
   LoginWidgets *widgets = g_new(LoginWidgets, 1);
   widgets->username_entry = user_entry;
   widgets->password_entry = pass_entry;
   widgets->dialog = edit_window;


   g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_credentials), widgets);


   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("New Username:"), 0, 0, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), user_entry, 1, 0, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), gtk_label_new("New Password:"), 0, 1, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), pass_entry, 1, 1, 1, 1);
   gtk_grid_attach(GTK_GRID(grid), save_btn, 0, 2, 2, 1);


   gtk_window_set_child(GTK_WINDOW(edit_window), grid);
   gtk_widget_set_visible(edit_window, TRUE);
}


// ======= Birthday Cake Drawing =======
static void draw_cb(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer data) {
   cairo_set_source_rgb(cr, 1, 1, 1);
   cairo_paint(cr);


   cairo_set_source_rgb(cr, 0.9, 0.7, 0.5);
   cairo_rectangle(cr, 100, 250, 200, 50);
   cairo_fill(cr);


   cairo_set_source_rgb(cr, 1.0, 0.8, 0.7);
   cairo_rectangle(cr, 110, 200, 180, 50);
   cairo_fill(cr);


   cairo_set_source_rgb(cr, 1.0, 0.6, 0.7);
   cairo_rectangle(cr, 120, 160, 160, 40);
   cairo_fill(cr);


   cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
   cairo_move_to(cr, 120, 160);
   for (int i = 0; i <= 160; i += 20) {
       cairo_curve_to(cr, 125+i, 155+(i%40==0?5:-5), 135+i, 155+(i%40==0?5:-5), 140+i, 160);
   }
   cairo_line_to(cr, 280, 160);
   cairo_line_to(cr, 280, 150);
   cairo_line_to(cr, 120, 150);
   cairo_close_path(cr);
   cairo_fill(cr);


   cairo_set_source_rgb(cr, 0.2, 0.2, 1.0);
   for (int i = 0; i < 4; ++i) {
       cairo_rectangle(cr, 135 + i*35, 130, 5, 30);
       cairo_fill(cr);
   }


   cairo_set_source_rgb(cr, 1.0, 0.5, 0.0);
   for (int i = 0; i < 4; ++i) {
       cairo_arc(cr, 137 + i*35, 125, 5, 0, 2*M_PI);
       cairo_fill(cr);
   }
}


// ====== Birthday Cake Save Callback ======
static void on_cake_save_finish(GObject *source_object, GAsyncResult *res, gpointer user_data) {
   cairo_surface_t *surface = (cairo_surface_t *)user_data;


   GFile *file = gtk_file_dialog_save_finish(GTK_FILE_DIALOG(source_object), res, NULL);
   if (!file) return;


   char *path = g_file_get_path(file);


   // Convert cairo surface to GdkPixbuf for JPEG saving
   int width = cairo_image_surface_get_width(surface);
   int height = cairo_image_surface_get_height(surface);


   GdkPixbuf *pixbuf = gdk_pixbuf_new(GDK_COLORSPACE_RGB, TRUE, 8, width, height);


   // Copy surface data to pixbuf
   unsigned char *surface_data = cairo_image_surface_get_data(surface);
   unsigned char *pixbuf_data = gdk_pixbuf_get_pixels(pixbuf);


   int surface_stride = cairo_image_surface_get_stride(surface);
   int pixbuf_stride = gdk_pixbuf_get_rowstride(pixbuf);


   // Convert ARGB to RGB with alpha
   for (int y = 0; y < height; y++) {
       unsigned char *surface_row = surface_data + y * surface_stride;
       unsigned char *pixbuf_row = pixbuf_data + y * pixbuf_stride;


       for (int x = 0; x < width; x++) {
           // Cairo uses ARGB32, while GdkPixbuf uses RGBA
           unsigned char *surface_pixel = surface_row + x * 4;
           unsigned char *pixbuf_pixel = pixbuf_row + x * 4;


           // Copy RGB and alpha values
           pixbuf_pixel[0] = surface_pixel[2]; // R
           pixbuf_pixel[1] = surface_pixel[1]; // G
           pixbuf_pixel[2] = surface_pixel[0]; // B
           pixbuf_pixel[3] = surface_pixel[3]; // A
       }
   }


   // Save as JPEG (quality 90)
   GError *error = NULL;
   gdk_pixbuf_save(pixbuf, path, "jpeg", &error, "quality", "90", NULL);


   if (error) {
       g_printerr("Error saving JPEG: %s\n", error->message);
       g_error_free(error);
   } else {
       g_print("Successfully saved cake as JPEG: %s\n", path);
   }


   g_object_unref(pixbuf);
   g_free(path);
   cairo_surface_destroy(surface);
}


void on_save_cake_clicked(GtkButton *, gpointer drawing_area_ptr) {
   GtkWidget *drawing_area = GTK_WIDGET(drawing_area_ptr);
   int width = 500, height = 400;


   cairo_surface_t *surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, width, height);
   cairo_t *cr = cairo_create(surface);
   draw_cb(GTK_DRAWING_AREA(drawing_area), cr, width, height, NULL);
   cairo_destroy(cr);


   GtkFileDialog *dialog = gtk_file_dialog_new();
   GtkFileFilter *filter = gtk_file_filter_new();


   // Set up file filter for JPEG files
   gtk_file_filter_add_mime_type(filter, "image/jpeg");
   gtk_file_filter_set_name(filter, "JPEG images");
   gtk_file_dialog_set_default_filter(dialog, filter);


   // Set default name with .jpg extension
   GFile* default_file = g_file_new_for_path("birthday_cake.jpg");
   gtk_file_dialog_set_initial_file(dialog, default_file);
   g_object_unref(default_file);


   // Show the save dialog
   gtk_file_dialog_save(dialog, GTK_WINDOW(cake_window), NULL, on_cake_save_finish, surface);
}


void open_cake_window() {
   cake_window = gtk_window_new();
   gtk_window_set_title(GTK_WINDOW(cake_window), "Birthday Cake");
   gtk_window_set_default_size(GTK_WINDOW(cake_window), 500, 450);


   GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);


   // Drawing area
   GtkWidget *drawing_area = gtk_drawing_area_new();
   gtk_drawing_area_set_content_width(GTK_DRAWING_AREA(drawing_area), 500);
   gtk_drawing_area_set_content_height(GTK_DRAWING_AREA(drawing_area), 400);
   gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(drawing_area), draw_cb, NULL, NULL);


   // Save button
   GtkWidget *save_btn = gtk_button_new_with_label("Save Cake as Image");
   g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_cake_clicked), drawing_area);


   gtk_box_append(GTK_BOX(vbox), drawing_area);
   gtk_box_append(GTK_BOX(vbox), save_btn);


   gtk_window_set_child(GTK_WINDOW(cake_window), vbox);
   gtk_widget_set_visible(cake_window, TRUE);
}


// Forward declaration
static void on_activate(GtkApplication *app, gpointer user_data);


// ======= App Entry Point =======
int main(int argc, char **argv) {
   g_print("Starting app\n");


   GtkApplication *app = gtk_application_new("com.example.final275", G_APPLICATION_DEFAULT_FLAGS);
   g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);


   int status = g_application_run(G_APPLICATION(app), argc, argv);
   g_object_unref(app);
   return status;
}


// Actual function definition
static void on_activate(GtkApplication *app, gpointer user_data) {
   g_print("Showing login window\n");
   show_login_dialog(app);
}

