#include <gtk/gtk.h>
#include "platform.h"
#include "user.h"
#include "gtk_helpers.h"

/* External globals */
extern struct LoggedUser loggedUser;
extern int categoryCount;


void createLabel(GtkWidget **label, gchar *text, gchar *cssClass, gint x, gint y, GtkWidget *layout)
{
    *label = gtk_label_new(text);
    gtk_style_context_add_class(gtk_widget_get_style_context(*label), cssClass);
    gtk_layout_put(GTK_LAYOUT(layout), *label, x, y);
}

void createField(GtkWidget **field, gint maxChars, gint widthChars, gchar *placeholder,
                 gint x, gint y, gboolean editable, gboolean hasText, gchar *text,
                 GtkWidget *layout)
{
    *field = gtk_entry_new();
    gtk_entry_set_max_length(GTK_ENTRY(*field), maxChars);
    gtk_entry_set_width_chars(GTK_ENTRY(*field), widthChars);
    gtk_entry_set_placeholder_text(GTK_ENTRY(*field), placeholder);
    gtk_editable_set_editable(GTK_EDITABLE(*field), editable);
    if (hasText == TRUE)
        gtk_entry_set_text(GTK_ENTRY(*field), text);
    gtk_layout_put(GTK_LAYOUT(layout), *field, x, y);
}

void createCombobox(GtkWidget **combobox, GtkWidget *layout, gint x, gint y)
{
    *combobox = gtk_combo_box_text_new();
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(*combobox),
                                   "Clique aqui para ver suas categorias");

    int i;
    for (i = 0; i < categoryCount; i++)
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(*combobox),
                                       loggedUser.categories[i].name);

    gtk_combo_box_set_active(GTK_COMBO_BOX(*combobox), 0);
    gtk_layout_put(GTK_LAYOUT(layout), *combobox, x, y);
}

void createButton(GtkWidget **btn, gchar *text, gint x, gint y, GtkWidget *layout)
{
    *btn = gtk_button_new_with_label(text);
    gtk_layout_put(GTK_LAYOUT(layout), *btn, x, y);
}

void createTextarea(GtkWidget **textarea, GtkTextBuffer **buffer,
                    gint width, gint height, gint x, gint y,
                    gchar *cssClass, gboolean editable, GtkWidget *layout)
{
    GtkWidget *scrolledWindow;

    *textarea = gtk_text_view_new();
    *buffer   = gtk_text_view_get_buffer(GTK_TEXT_VIEW(*textarea));

    gtk_text_view_set_editable(GTK_TEXT_VIEW(*textarea), editable);

    scrolledWindow = gtk_scrolled_window_new(NULL, NULL);
    gtk_container_add(GTK_CONTAINER(scrolledWindow), *textarea);
    gtk_widget_set_size_request(scrolledWindow, width, height);
    gtk_style_context_add_class(gtk_widget_get_style_context(scrolledWindow), cssClass);

    gtk_layout_put(GTK_LAYOUT(layout), scrolledWindow, x, y);
}

void appendToTextarea(GtkTextBuffer **buffer, GtkTextIter *iter, gchar *text)
{
    gtk_text_buffer_get_iter_at_offset(*buffer, iter, 0);
    gtk_text_buffer_insert(*buffer, iter, text, -1);
}

int getActiveRadioIndex(GtkWidget *radioBtn)
{
    GSList *group = gtk_radio_button_get_group(GTK_RADIO_BUTTON(radioBtn));
    int idx = 0;
    for (GSList *l = group; l != NULL; l = l->next, idx++) {
        GtkToggleButton *btn = l->data;
        if (gtk_toggle_button_get_active(btn)) {
            return idx;
        }
    }
    return 0; // Default para o primeiro
}

void showWarningDialog(GtkWidget *windowForm, gchar *message)
{
    GtkWidget *warningWindow;

    warningWindow = gtk_message_dialog_new(GTK_WINDOW(windowForm),
                                           GTK_DIALOG_MODAL,
                                           GTK_MESSAGE_WARNING,
                                           GTK_BUTTONS_OK,
                                           message);
    gtk_widget_show_all(warningWindow);
    g_signal_connect(GTK_DIALOG(warningWindow), "response",
                     G_CALLBACK(gtk_widget_destroy), warningWindow);
}

void clearTextBuffer(GtkTextBuffer *buffer)
{
    GtkTextIter start, end;
    gtk_text_buffer_get_bounds(buffer, &start, &end);
    gtk_text_buffer_delete(buffer, &start, &end);
}

void loadCss(GtkCssProvider **cssProvider)
{
    gtk_css_provider_load_from_path(*cssProvider, "assets" PATH_SEP "style.css", NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(),
                                              GTK_STYLE_PROVIDER(*cssProvider),
                                              GTK_STYLE_PROVIDER_PRIORITY_USER);
}
