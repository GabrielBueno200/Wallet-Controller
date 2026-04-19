#ifndef GTK_HELPERS_H
#define GTK_HELPERS_H

#include <gtk/gtk.h>

void createLabel(GtkWidget **label, gchar *text, gchar *cssClass, gint x, gint y, GtkWidget *layout);

void createField(GtkWidget **field, gint maxChars, gint widthChars, gchar *placeholder,
                 gint x, gint y, gboolean editable, gboolean hasText, gchar *text,
                 GtkWidget *layout);

void createCombobox(GtkWidget **combobox, GtkWidget *layout, gint x, gint y);

void createButton(GtkWidget **btn, gchar *text, gint x, gint y, GtkWidget *layout);

void createTextarea(GtkWidget **textarea, GtkTextBuffer **buffer,
                    gint width, gint height, gint x, gint y,
                    gchar *cssClass, gboolean editable, GtkWidget *layout);

void appendToTextarea(GtkTextBuffer **buffer, GtkTextIter *iter, gchar *text);

int  getActiveRadioIndex(GtkWidget *radioBtn);

void showWarningDialog(GtkWidget *windowForm, gchar *message);

void clearTextBuffer(GtkTextBuffer *buffer);

void loadCss(GtkCssProvider **cssProvider);

#endif /* GTK_HELPERS_H */
