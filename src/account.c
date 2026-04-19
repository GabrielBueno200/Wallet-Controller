#include <locale.h>
#include <gtk/gtk.h>
#include <string.h>
#include <stdio.h>
#include "constants.h"
#include "platform.h"
#include "main_tabs.h"
#include "user.h"
#include "gtk_helpers.h"
#include "transaction.h"
#include "account.h"

/* -----------------------------------------------------------------------
   External globals
----------------------------------------------------------------------- */
extern struct LoggedUser  loggedUser;
extern int                categoryCount;
extern struct Transaction *transactions;
extern GtkWidget          *fieldName;
extern GtkWidget          *window;

extern struct UserTabFields  *categoriesTabData;
extern struct TransactionFields *transactionsTabData;
extern struct UserTabFields  *userTabData;

/* -----------------------------------------------------------------------
   Session
----------------------------------------------------------------------- */

/* Free all heap allocations and exit the GTK main loop */
void onLogout(void)
{
    g_free(loggedUser.categories);
    g_free(transactions);
    g_free(categoriesTabData);
    g_free(transactionsTabData);
    g_free(userTabData);
    gtk_main_quit();
}

/* -----------------------------------------------------------------------
   Persistence
----------------------------------------------------------------------- */

/* Rewrite conta.txt with the updated balance */
void updateBalanceFile(gchar *newBalance)
{
    char filePath[MAX_STR];
    buildFilePath(filePath, "conta");

    FILE *f = fopen(filePath, "w");
    fprintf(f, "%s\n", loggedUser.name);
    fprintf(f, "%s\n", loggedUser.password);

    double balance;
    sscanf(newBalance, "%lf", &balance);
    fprintf(f, "%.2f", balance);

    fclose(f);
}

/* -----------------------------------------------------------------------
   Change name
----------------------------------------------------------------------- */

void updateNameFile(GtkDialog *dialog, gint responseId, GtkWidget *fieldNewName)
{
    char filePath[MAX_STR];
    buildFilePath(filePath, "conta");

    FILE *f = fopen(filePath, "w");
    fprintf(f, "%s\n", gtk_entry_get_text(GTK_ENTRY(fieldNewName)));
    fprintf(f, "%s\n", loggedUser.password);
    fprintf(f, "%.2f", loggedUser.balance);
    fclose(f);

    snprintf(loggedUser.name, sizeof(loggedUser.name),
             "%s", gtk_entry_get_text(GTK_ENTRY(fieldNewName)));
    gtk_entry_set_text(GTK_ENTRY(fieldName),
                       gtk_entry_get_text(GTK_ENTRY(fieldNewName)));

    showWarningDialog(window, "Seu nome foi atualizado com sucesso!");
    gtk_widget_destroy(GTK_WIDGET(dialog));
}

void changeNameDialog(GtkWidget *btn)
{
    GtkWidget *dialog, *area, *label, *field;

    dialog = gtk_dialog_new_with_buttons("Alterar Nome",
                                         GTK_WINDOW(window),
                                         GTK_DIALOG_MODAL,
                                         "OK", GTK_RESPONSE_OK,
                                         NULL);

    area  = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    label = gtk_label_new("Digite seu novo nome:");
    field = gtk_entry_new();

    gtk_container_add(GTK_CONTAINER(area), label);
    gtk_container_add(GTK_CONTAINER(area), field);
    gtk_widget_show_all(dialog);

    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(updateNameFile), field);
}

/* -----------------------------------------------------------------------
   Delete account
----------------------------------------------------------------------- */

void deleteAccount(GtkDialog *warningWindow, gint responseId)
{
    if (responseId == GTK_RESPONSE_CANCEL) {
        gtk_widget_destroy(GTK_WIDGET(warningWindow));
        return;
    }

    if (responseId == GTK_RESPONSE_OK) {
        char filePath[MAX_STR];
        int  i;

        /* Remove all category files */
        for (i = 0; i < categoryCount; i++) {
            buildFilePath(filePath, loggedUser.categories[i].name);
            remove(filePath);
        }

        /* Remove conta.txt */
        buildFilePath(filePath, "conta");
        remove(filePath);

        /* Remove user directory */
        if (OS_RMDIR(loggedUser.cpf) != -1) {
            showWarningDialog(window, "Conta removida com sucesso!");
            gtk_widget_destroy(GTK_WIDGET(warningWindow));
            onLogout();
        } else {
            showWarningDialog(window, "Erro ao remover conta!");
            gtk_widget_destroy(GTK_WIDGET(warningWindow));
        }
    }
}

void confirmDeleteAccount(GtkWidget *btn, struct UserTabFields *data)
{
    GtkWidget *warningWindow = gtk_message_dialog_new(
        GTK_WINDOW(window),
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_WARNING,
        GTK_BUTTONS_OK_CANCEL,
        "Aviso: sua conta será excluída permanentemente!\nVocê tem certeza?");

    gtk_widget_show_all(warningWindow);
    g_signal_connect(GTK_DIALOG(warningWindow), "response",
                     G_CALLBACK(deleteAccount), NULL);
}
