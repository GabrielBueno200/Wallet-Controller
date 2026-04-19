#include <locale.h>
#include <stdlib.h>
#include <gtk/gtk.h>
#include <string.h>
#include "constants.h"
#include "registration.h"
#include "user.h"
#include "gtk_helpers.h"
#include "auth_form.h"

/* -----------------------------------------------------------------------
   Global state
----------------------------------------------------------------------- */
struct RegisterFormData *registerForm;
struct LoginFormData    *loginForm;

/* -----------------------------------------------------------------------
   Login tab
----------------------------------------------------------------------- */

void addLoginTab(GtkWidget *windowForm, GtkWidget *formTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel, *labelCpf, *labelPassword;
    GtkWidget *fieldCpf, *fieldPassword, *btnLogin;

    loginForm = malloc(sizeof(struct LoginFormData));

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    createLabel(&labelCpf,      "Seu CPF:",      "ignore", 150,  95, tab);
    createLabel(&labelPassword,  "Sua senha:", "ignore", 150, 170, tab);

    createField(&fieldCpf,      11, 18, "Digite seu CPF",      100, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldPassword, 11, 18, "Digite sua senha", 100, 195, TRUE, FALSE, NULL, tab);
    gtk_entry_set_visibility(GTK_ENTRY(fieldPassword), FALSE);

    createButton(&btnLogin, "Entrar", 150, 250, tab);

    loginForm->window        = windowForm;
    loginForm->fieldCpf      = fieldCpf;
    loginForm->fieldPassword = fieldPassword;

    g_signal_connect(btnLogin, "clicked", G_CALLBACK(validateLogin), loginForm);

    gtk_notebook_append_page(GTK_NOTEBOOK(formTabs), tab, tabLabel);
}

/* -----------------------------------------------------------------------
   Register tab
----------------------------------------------------------------------- */

void addRegisterTab(GtkWidget *windowForm, GtkWidget *formTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel;
    GtkWidget *labelName, *labelBalance, *labelCpf, *labelCategories, *labelPassword;
    GtkWidget *fieldName, *fieldBalance, *fieldPassword, *fieldCpf, *btnRegister, *textarea;
    GtkTextBuffer *buffer;

    /* Load CSS on registration tab (first visible tab) */
    GtkCssProvider *cssProvider = gtk_css_provider_new();
    loadCss(&cssProvider);

    registerForm = malloc(sizeof(struct RegisterFormData));

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    /* Labels */
    createLabel(&labelName,       "Seu nome:",                          "ignore", 70,  25, tab);
    createLabel(&labelCategories, "Suas categorias\n(uma por linha):",   "ignore", 240, 25, tab);
    createLabel(&labelBalance,    "Seu saldo:",                        "ignore", 75,  95, tab);
    createLabel(&labelCpf,        "Seu CPF:",                           "ignore", 80, 165, tab);
    createLabel(&labelPassword,   "Sua senha:",                       "ignore", 80, 240, tab);

    /* Fields */
    createField(&fieldName,     MAX_STR, 18, "Digite seu nome",                  30,  50, TRUE, FALSE, NULL, tab);
    createField(&fieldBalance,  11,      18, "Digite seu saldo",                  30, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldCpf,      11,      18, "Digite seu CPF (apenas números)",   30, 190, TRUE, FALSE, NULL, tab);
    createField(&fieldPassword, 11,      18, "Digite sua senha",                  30, 265, TRUE, FALSE, NULL, tab);
    gtk_entry_set_visibility(GTK_ENTRY(fieldPassword), FALSE);

    /* Textarea for categories */
    createTextarea(&textarea, &buffer, 175, 250, 240, 65, "textarea", TRUE, tab);

    /* Register button */
    btnRegister = gtk_button_new_with_label("Cadastrar");
    gtk_layout_put(GTK_LAYOUT(tab), btnRegister, 175, 330);

    /* Pack data struct */
    registerForm->window        = windowForm;
    registerForm->fieldName     = fieldName;
    registerForm->fieldCpf      = fieldCpf;
    registerForm->fieldBalance  = fieldBalance;
    registerForm->fieldPassword = fieldPassword;
    registerForm->buffer        = buffer;

    g_signal_connect(btnRegister, "clicked", G_CALLBACK(registerUser), registerForm);

    gtk_notebook_append_page(GTK_NOTEBOOK(formTabs), tab, tabLabel);
}
