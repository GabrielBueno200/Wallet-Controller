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
#include "category.h"

/* -----------------------------------------------------------------------
   External globals
----------------------------------------------------------------------- */
extern struct LoggedUser  loggedUser;
extern int                categoryCount;
extern GtkWidget         *comboboxTransactions;
extern GtkWidget         *comboboxCategories;
extern GtkWidget         *comboboxAccount;
extern GtkWidget         *window;

/* -----------------------------------------------------------------------
   Combobox helpers
----------------------------------------------------------------------- */

void clearCombobox(GtkWidget *combobox)
{
    gtk_combo_box_text_remove_all(GTK_COMBO_BOX_TEXT(combobox));
}

void rebuildCombobox(GtkWidget *combobox)
{
    clearCombobox(combobox);
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combobox),
                                   "Clique aqui para ver suas categorias registradas");
    int i;
    for (i = 0; i < categoryCount; i++)
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combobox),
                                       loggedUser.categories[i].name);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox), 0);
}

void addCategoryToCombobox(GtkWidget *combobox)
{
    gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combobox),
                                   loggedUser.categories[categoryCount - 1].name);
}

void removeCategoryFromCombobox(GtkWidget *combobox, int pos)
{
    gtk_combo_box_text_remove(GTK_COMBO_BOX_TEXT(combobox), pos);
    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox), pos - 1);
}

/* -----------------------------------------------------------------------
   Add category
----------------------------------------------------------------------- */

void addCategory(GtkDialog *dialog, gint responseId, struct UserTabFields *data)
{
    categoryCount++;
    loggedUser.categories = realloc(loggedUser.categories,
                                    sizeof(struct UserCategory) * categoryCount);

    snprintf(loggedUser.categories[categoryCount - 1].name,
             sizeof(loggedUser.categories[categoryCount - 1].name),
             "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldDialog)));

    char filePath[MAX_STR];
    buildFilePath(filePath, loggedUser.categories[categoryCount - 1].name);

    FILE *f = fopen(filePath, "w");
    if (f) {
        char msg[MAX_STR];
        snprintf(msg, sizeof(msg), "Categoria '%s' adicionada com sucesso!\n",
                 loggedUser.categories[categoryCount - 1].name);
        showWarningDialog(window, msg);

        gtk_widget_destroy(GTK_WIDGET(dialog));
        fclose(f);

        addCategoryToCombobox(comboboxCategories);
        addCategoryToCombobox(comboboxAccount);
        addCategoryToCombobox(comboboxTransactions);
    } else {
        showWarningDialog(window, "Erro ao criar categoria!");
    }
}

void addCategoryDialog(GtkWidget *btn, struct UserTabFields *data)
{
    GtkWidget *dialog, *area, *label, *field;

    dialog = gtk_dialog_new_with_buttons("Nova Categoria",
                                         GTK_WINDOW(window),
                                         GTK_DIALOG_MODAL,
                                         "OK", GTK_RESPONSE_OK,
                                         NULL);

    area  = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    label = gtk_label_new("Digite o nome da categoria:");
    field = gtk_entry_new();

    gtk_container_add(GTK_CONTAINER(area), label);
    gtk_container_add(GTK_CONTAINER(area), field);
    gtk_widget_show_all(dialog);

    data->fieldDialog = field;
    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(addCategory), data);
}

/* -----------------------------------------------------------------------
   Delete category
----------------------------------------------------------------------- */

void deleteCategory(GtkDialog *warningWindow, gint responseId, struct UserTabFields *data)
{
    if (responseId == GTK_RESPONSE_CANCEL) {
        gtk_widget_destroy(GTK_WIDGET(warningWindow));
        return;
    }

    if (responseId == GTK_RESPONSE_OK) {
        int pos = gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxCategories));

        /* Build auxiliary array without the removed entry */
        struct UserCategory *aux = malloc(sizeof(struct UserCategory) * (categoryCount - 1));
        int j, k = 0;
        for (j = 0; j < categoryCount; j++) {
            if (strcmp(loggedUser.categories[j].name,
                       loggedUser.categories[pos - 1].name) != 0)
            {
                aux[k++] = loggedUser.categories[j];
            }
        }

        char filePath[MAX_STR];
        buildFilePath(filePath, loggedUser.categories[pos - 1].name);

        if (remove(filePath) == 0) {
            char notice[MAX_STR];
            snprintf(notice, sizeof(notice), "Categoria '%s' removida com sucesso!\n",
                     loggedUser.categories[pos - 1].name);

            removeCategoryFromCombobox(comboboxCategories, pos);
            removeCategoryFromCombobox(comboboxAccount,    pos);
            removeCategoryFromCombobox(comboboxTransactions, pos);

            showWarningDialog(window, notice);
            gtk_widget_destroy(GTK_WIDGET(warningWindow));
        } else {
            showWarningDialog(window, "Erro ao remover categoria!");
        }

        categoryCount--;
        loggedUser.categories = realloc(loggedUser.categories,
                                        sizeof(struct UserCategory) * categoryCount);
        memcpy(loggedUser.categories, aux, sizeof(struct UserCategory) * categoryCount);
        free(aux);
    }
}

void confirmDeleteCategory(GtkWidget *btn, struct UserTabFields *data)
{
    if (gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxCategories)) == 0) {
        showWarningDialog(window, "Por favor, selecione uma categoria primeiro!");
        return;
    }

    char message[MAX_STR];
    snprintf(message, sizeof(message), "Aviso: a categoria '%s' será removida!",
             gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(comboboxCategories)));

    GtkWidget *warningWindow = gtk_message_dialog_new(GTK_WINDOW(window),
                                                       GTK_DIALOG_MODAL,
                                                       GTK_MESSAGE_WARNING,
                                                       GTK_BUTTONS_OK_CANCEL,
                                                       message);
    gtk_widget_show_all(warningWindow);
    g_signal_connect(GTK_DIALOG(warningWindow), "response",
                     G_CALLBACK(deleteCategory), data);
}

/* -----------------------------------------------------------------------
   Rename category
----------------------------------------------------------------------- */

void setCategoryName(GtkDialog *dialog, gint responseId, struct UserTabFields *data)
{
    int pos = gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxCategories));

    char oldPath[MAX_STR];
    char newPath[MAX_STR];
    char newName[MAX_STR];

    buildFilePath(oldPath, loggedUser.categories[pos - 1].name);
    snprintf(newName, sizeof(newName), "%s",
             gtk_entry_get_text(GTK_ENTRY(data->fieldDialog)));
    buildFilePath(newPath, newName);

    if (rename(oldPath, newPath) == 0) {
        char notice[MAX_STR];
        snprintf(notice, sizeof(notice),
                 "Categoria '%s' renomeada para '%s' com sucesso!",
                 loggedUser.categories[pos - 1].name, newName);
        showWarningDialog(GTK_WIDGET(window), notice);
        gtk_widget_destroy(GTK_WIDGET(dialog));

        snprintf(loggedUser.categories[pos - 1].name,
                 sizeof(loggedUser.categories[pos - 1].name),
                 "%s", newName);

        rebuildCombobox(comboboxCategories);
        rebuildCombobox(comboboxAccount);
        rebuildCombobox(comboboxTransactions);
    } else {
        showWarningDialog(window, "Erro ao renomear categoria.");
    }
}

void renameCategoryDialog(GtkWidget *btn, struct UserTabFields *data)
{
    if (gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxCategories)) == 0) {
        showWarningDialog(window, "Por favor, selecione uma categoria primeiro!");
        return;
    }

    GtkWidget *dialog, *area, *label, *field;
    char labelText[MAX_STR];

    dialog = gtk_dialog_new_with_buttons("Renomear Categoria",
                                         GTK_WINDOW(window),
                                         GTK_DIALOG_MODAL,
                                         "OK", GTK_RESPONSE_OK,
                                         NULL);

    area  = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    snprintf(labelText, sizeof(labelText), "Novo nome para '%s':",
             gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(comboboxCategories)));
    label = gtk_label_new(labelText);
    field = gtk_entry_new();

    gtk_container_add(GTK_CONTAINER(area), label);
    gtk_container_add(GTK_CONTAINER(area), field);
    gtk_widget_show_all(dialog);

    data->fieldDialog = field;
    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(setCategoryName), data);
}
