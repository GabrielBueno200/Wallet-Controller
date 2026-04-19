#ifndef USER_H
#define USER_H

#include <stdio.h>
#include <gtk/gtk.h>
#include "constants.h"

/* Forward declaration — full definition is in auth_form.h */
struct LoginFormData;

struct UserCategory {
    char name[MAX_STR];
};

struct LoggedUser {
    int isLoggedIn;
    char name[MAX_STR];
    char cpf[MAX_STR];
    char password[MAX_STR];
    double balance;
    struct UserCategory *categories;
};

void stripNewline(char *str);
void setLoggedUser(char *cpf, char *name, double balance, char *password, GtkWidget *windowForm);
int  findUserByCpf(GtkWidget *windowForm, FILE **userFile, char *filePath, char *cpf);
void validateLogin(GtkWidget *btn, struct LoginFormData *data);

#endif /* USER_H */
