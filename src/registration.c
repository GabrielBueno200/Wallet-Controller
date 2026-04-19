#include <gtk/gtk.h>
#include <string.h>
#include <locale.h>
#include <stdio.h>
#include "constants.h"
#include "platform.h"
#include "registration.h"
#include "auth_form.h"
#include "gtk_helpers.h"

/* -----------------------------------------------------------------------
   Global state
----------------------------------------------------------------------- */
static int registrationError = 0;


/* -----------------------------------------------------------------------
   Directory / file creation
----------------------------------------------------------------------- */

/* Create the directory named after the user's CPF; returns 0 on success */
int createUserDirectory(char *cpf)
{
    return OS_MKDIR(cpf);
}

/* Create one .txt file per category listed in the textarea (newline-separated) */
void storeCategories(GtkTextBuffer *buffer, char *cpf)
{
    gchar *textContent;
    GtkTextIter iterStart, iterEnd;
    char filePath[MAX_STR];

    gtk_text_buffer_get_bounds(buffer, &iterStart, &iterEnd);
    textContent = gtk_text_buffer_get_text(buffer, &iterStart, &iterEnd, FALSE);

    gchar **categoryList = g_strsplit(textContent, "\n", MAX_STR);
    g_free(textContent);

    int i;
    for (i = 0; i < (int)g_strv_length(categoryList); i++) {
        snprintf(filePath, sizeof(filePath), "%s" PATH_SEP "%s.txt", cpf, categoryList[i]);
        FILE *f = fopen(filePath, "w");
        if (f) fclose(f);
    }

    g_strfreev(categoryList);
}

/* -----------------------------------------------------------------------
   Persistence
----------------------------------------------------------------------- */

/* Write the user's account file (conta.txt) and show a result dialog */
void saveUser(struct Person person, GtkWidget *windowForm)
{
    char notice[MAX_STR];

    if (createUserDirectory(person.cpf) != -1) {
        char filePath[MAX_STR];
        snprintf(filePath, sizeof(filePath), "%s" PATH_SEP "conta.txt", person.cpf);

        FILE *userFile = fopen(filePath, "w");
        fprintf(userFile, "%s\n",   person.name);
        fprintf(userFile, "%s\n",   person.password);
        fprintf(userFile, "%.2f",   person.balance);
        fclose(userFile);

        snprintf(notice, sizeof(notice), "%s", "Cadastro realizado com sucesso!");
        registrationError = 0;
    } else {
        snprintf(notice, sizeof(notice), "%s",
                 "Erro: já existe um usuário com este CPF!");
        registrationError = 1;
    }

    GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(windowForm),
                                               GTK_DIALOG_MODAL,
                                               GTK_MESSAGE_WARNING,
                                               GTK_BUTTONS_OK,
                                               notice);
    gtk_widget_show_all(dialog);
    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(gtk_widget_destroy), dialog);
}

/* -----------------------------------------------------------------------
   Callback
----------------------------------------------------------------------- */

/* GTK callback: collect form fields, create the user, and store categories */
void registerUser(GtkWidget *btn, struct RegisterFormData *data)
{
    struct Person person;

    snprintf(person.name,     sizeof(person.name),
             "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldName)));
    snprintf(person.cpf,      sizeof(person.cpf),
             "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldCpf)));
    snprintf(person.password, sizeof(person.password),
             "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldPassword)));
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldBalance)), "%lf", &person.balance);

    saveUser(person, data->window);
    storeCategories(data->buffer, person.cpf);
}
