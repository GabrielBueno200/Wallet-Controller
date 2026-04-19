#ifndef AUTH_FORM_H
#define AUTH_FORM_H

#include <gtk/gtk.h>

/* Form data passed to registration callbacks */
struct RegisterFormData {
    GtkWidget      *window;
    GtkWidget      *fieldName;
    GtkWidget      *fieldCpf;
    GtkWidget      *fieldBalance;
    GtkWidget      *fieldPassword;
    GtkTextBuffer  *buffer;
};

/* Form data passed to login callbacks */
struct LoginFormData {
    GtkWidget *window;
    GtkWidget *fieldCpf;
    GtkWidget *fieldPassword;
};

void addLoginTab(GtkWidget *windowForm, GtkWidget *formTabs, char *title, GtkWidget *tab);
void addRegisterTab(GtkWidget *windowForm, GtkWidget *formTabs, char *title, GtkWidget *tab);

#endif /* AUTH_FORM_H */
