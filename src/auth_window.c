#include <locale.h>
#include <gtk/gtk.h>
#include <string.h>
#include "auth_form.h"
#include "auth_window.h"

/* -----------------------------------------------------------------------
   External globals
----------------------------------------------------------------------- */
extern struct RegisterFormData *registerForm;
extern struct LoginFormData    *loginForm;

/* -----------------------------------------------------------------------
   Callbacks
----------------------------------------------------------------------- */

/* Close the auth window and clean up form allocations */
static void onAuthWindowClose(void)
{
    g_free(registerForm);
    g_free(loginForm);
    gtk_main_quit();
}

/* -----------------------------------------------------------------------
   Build auth window
----------------------------------------------------------------------- */

void createAuthTabs(GtkWidget *windowForm, GtkWidget *layoutLogin, GtkWidget *layoutRegister)
{
    GtkWidget *formTabs, *vbox;

    vbox     = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    formTabs = gtk_notebook_new();

    gtk_notebook_set_scrollable(GTK_NOTEBOOK(formTabs), TRUE);
    gtk_notebook_set_tab_pos(GTK_NOTEBOOK(formTabs), GTK_POS_LEFT);

    addRegisterTab(windowForm, formTabs, "Cadastro", layoutRegister);
    addLoginTab(windowForm, formTabs, "Login", layoutLogin);

    gtk_container_add(GTK_CONTAINER(windowForm), vbox);
    gtk_box_pack_start(GTK_BOX(vbox), formTabs, TRUE, TRUE, 0);
}

void showAuthWindow(void)
{
    GtkWidget *windowForm, *layoutLogin = NULL, *layoutRegister = NULL;

    windowForm = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_resizable(GTK_WINDOW(windowForm), FALSE);
    gtk_window_set_title(GTK_WINDOW(windowForm), "Controlador de Gastos");
    gtk_window_set_default_size(GTK_WINDOW(windowForm), 520, 420);

    createAuthTabs(windowForm, layoutLogin, layoutRegister);

    g_signal_connect(windowForm, "destroy", G_CALLBACK(onAuthWindowClose), NULL);

    gtk_widget_show_all(windowForm);
    gtk_main();
}
