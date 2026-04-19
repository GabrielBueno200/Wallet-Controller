#include <locale.h>
#include <gtk/gtk.h>
#include <string.h>
#include "user.h"
#include "account.h"
#include "auth_window.h"
#include "main_tabs.h"
#include "gtk_helpers.h"

/* -----------------------------------------------------------------------
   External globals
----------------------------------------------------------------------- */
extern struct LoggedUser loggedUser;
extern GtkWidget        *window;

/* -----------------------------------------------------------------------
   Main window
----------------------------------------------------------------------- */

/* Build the notebook with the four main application tabs */
void createMainWindowTabs(GtkWidget *win)
{
    GtkWidget *windowTabs, *vbox;
    GtkWidget *tabUser = NULL, *tabAbout = NULL, *tabTransactions = NULL, *tabCategories = NULL;

    vbox       = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    windowTabs = gtk_notebook_new();

    gtk_notebook_set_scrollable(GTK_NOTEBOOK(windowTabs), TRUE);
    gtk_notebook_set_tab_pos(GTK_NOTEBOOK(windowTabs), GTK_POS_TOP);

    addUserTab(windowTabs,         "Minha Conta",           tabUser);
    addTransactionsTab(windowTabs, "Registrar Transação",  tabTransactions);
    addCategoriesTab(windowTabs,   "Categorias",            tabCategories);
    addAboutTab(windowTabs,        "Sobre",                 tabAbout);

    gtk_box_pack_start(GTK_BOX(vbox), windowTabs, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(win), vbox);
}

/* -----------------------------------------------------------------------
   Entry point
----------------------------------------------------------------------- */

/* The window global is used by many modules to anchor dialogs */
GtkWidget *window;

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);
    setlocale(LC_ALL, "");

    loggedUser.isLoggedIn = 0;
    showAuthWindow();

    if (loggedUser.isLoggedIn == 1) {
        GtkCssProvider *cssProvider = gtk_css_provider_new();
        loadCss(&cssProvider);

        window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
        gtk_window_set_resizable(GTK_WINDOW(window), FALSE);
        gtk_window_set_title(GTK_WINDOW(window), "Controlador de Gastos");
        gtk_window_set_default_size(GTK_WINDOW(window), 600, 500);

        createMainWindowTabs(window);

        gtk_widget_show_all(window);
        g_signal_connect(window, "destroy", G_CALLBACK(onLogout), NULL);
        gtk_main();
    }

    return 0;
}
