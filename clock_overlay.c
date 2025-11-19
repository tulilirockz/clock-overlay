#include "glib.h"
#include "glibconfig.h"
#include "gtk4-layer-shell.h"
#include <gtk/gtk.h>
#include <stdio.h>
#include <time.h>

gboolean update_label(void *data) {
  GtkWidget *clock_label = data;

  time_t rawtime;
  struct tm *timeinfo;

  time(&rawtime);
  timeinfo = localtime(&rawtime);

  g_autofree char *outstr = g_strdup_printf("<span font_desc=\"15.0\">%02d:%02d:%02d</span>",
          timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);

  gtk_label_set_markup(GTK_LABEL(clock_label), outstr);

  return TRUE;
}

static void activate(GtkApplication *app, void *_data) {
  (void)_data;

  GtkWindow *gtk_window = GTK_WINDOW(gtk_application_window_new(app));

  gtk_layer_init_for_window(gtk_window);
  gtk_layer_set_layer(gtk_window, GTK_LAYER_SHELL_LAYER_TOP);
  gtk_layer_set_margin(gtk_window, GTK_LAYER_SHELL_EDGE_LEFT, 0);
  gtk_layer_set_margin(gtk_window, GTK_LAYER_SHELL_EDGE_RIGHT, 10);
  gtk_layer_set_margin(gtk_window, GTK_LAYER_SHELL_EDGE_TOP, 10);
  gtk_layer_set_margin(gtk_window, GTK_LAYER_SHELL_EDGE_BOTTOM,
                       0); // 0 is default

  // ... or like this
  // Anchors are if the window is pinned to each edge of the output
  static const gboolean anchors[] = {FALSE, TRUE, TRUE, FALSE};
  for (int i = 0; i < GTK_LAYER_SHELL_EDGE_ENTRY_NUMBER; i++) {
    gtk_layer_set_anchor(gtk_window, i, anchors[i]);
  }

  // Set up a widget
  GtkWidget *label = gtk_label_new("");
  update_label(label);

  gtk_window_set_child(gtk_window, label);
  gtk_window_present(gtk_window);
  g_timeout_add_seconds(1, update_label, label);
}

int main(int argc, char **argv) {
  GtkApplication *app = gtk_application_new(
      "com.github.wmww.gtk4-layer-shell.example", G_APPLICATION_DEFAULT_FLAGS);
  g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
  int status = g_application_run(G_APPLICATION(app), argc, argv);
  g_object_unref(app);
  return status;
}
