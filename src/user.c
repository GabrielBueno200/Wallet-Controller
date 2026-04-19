#include <gtk/gtk.h>
#include <string.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include "constants.h"
#include "platform.h"
#include "user.h"
#include "auth_form.h"
#include "gtk_helpers.h"

/* -----------------------------------------------------------------------
   Global state
----------------------------------------------------------------------- */
struct LoggedUser loggedUser;
int categoryCount = 0;

/* External — defined in auth_form.c */
extern struct RegisterFormData *registerForm;


/* -----------------------------------------------------------------------
   Helpers
----------------------------------------------------------------------- */

/* Remove trailing newline from a string */
void stripNewline(char *str)
{
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n')
        str[len - 1] = '\0';
}

/* -----------------------------------------------------------------------
   Session
----------------------------------------------------------------------- */

/* Populate loggedUser and close the auth window after successful login */
void setLoggedUser(char *cpf, char *name, double balance, char *password, GtkWidget *windowForm)
{
    loggedUser.isLoggedIn = 1;

    snprintf(loggedUser.cpf,      sizeof(loggedUser.cpf),      "%s", cpf);
    snprintf(loggedUser.name,     sizeof(loggedUser.name),      "%s", name);
    snprintf(loggedUser.password, sizeof(loggedUser.password),  "%s", password);
    loggedUser.balance = balance;

    /* Read category files from the user's directory */
    DIR           *dir;
    struct dirent *entry;

    dir = opendir(cpf);
    loggedUser.categories = malloc(sizeof(struct UserCategory));

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, "conta.txt") != 0 &&
            strcmp(entry->d_name, ".")         != 0 &&
            strcmp(entry->d_name, "..")        != 0)
        {
            snprintf(loggedUser.categories[categoryCount].name,
                     sizeof(loggedUser.categories[categoryCount].name),
                     "%s", entry->d_name);

            /* Strip the .txt extension */
            int len = (int)strlen(loggedUser.categories[categoryCount].name) - 4;
            loggedUser.categories[categoryCount].name[len] = '\0';

            categoryCount++;
            loggedUser.categories = realloc(loggedUser.categories,
                                            sizeof(struct UserCategory) * (categoryCount + 1));
        }
    }

    closedir(dir);
    gtk_widget_destroy(windowForm);
}

/* -----------------------------------------------------------------------
   Login
----------------------------------------------------------------------- */

/* Locate the user's account file by CPF; returns 1 on success */
int findUserByCpf(GtkWidget *windowForm, FILE **userFile, char *filePath, char *cpf)
{
    snprintf(filePath, MAX_STR, "%s" PATH_SEP "conta.txt", cpf);
    *userFile = fopen(filePath, "r");

    if (*userFile) {
        return 1;
    } else {
        showWarningDialog(windowForm, "Erro: Credenciais inválidas!");
        return 0;
    }
}

/* Validate login credentials and open the main window on success */
void validateLogin(GtkWidget *btn, struct LoginFormData *data)
{
    char cpf[MAX_STR];
    char password[MAX_STR];
    char filePath[MAX_STR];

    FILE *userFile;

    snprintf(cpf, sizeof(cpf), "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldCpf)));

    if (!findUserByCpf(data->window, &userFile, filePath, cpf))
        return;

    snprintf(password, sizeof(password), "%s",
             gtk_entry_get_text(GTK_ENTRY(data->fieldPassword)));

    /* Read name, password, and balance from conta.txt */
    char  line[MAX_STR];
    char  fileName[MAX_STR];
    char  filePassword[MAX_STR];
    double fileBalance;
    int   lineNum = 1;

    while (fgets(line, sizeof(line), userFile) != NULL) {
        if (lineNum == 1) {
            snprintf(fileName, sizeof(fileName), "%s", line);
            stripNewline(fileName);
        } else if (lineNum == 2) {
            snprintf(filePassword, sizeof(filePassword), "%s", line);
            stripNewline(filePassword);
        } else {
            sscanf(line, "%lf", &fileBalance);
        }
        lineNum++;
    }

    fclose(userFile);

    if (strcmp(filePassword, password) == 0) {
        setLoggedUser(cpf, fileName, fileBalance, filePassword, data->window);
    } else {
        showWarningDialog(data->window, "Senha incorreta!");
    }
}
