#ifndef REGISTRATION_H
#define REGISTRATION_H

#include <gtk/gtk.h>
#include "constants.h"

/* Forward declaration — full definition is in auth_form.h */
struct RegisterFormData;

struct Person {
    char   name[MAX_STR];
    char   cpf[MAX_STR];
    char   password[MAX_STR];
    double balance;
};

int  createUserDirectory(char *cpf);
void storeCategories(GtkTextBuffer *buffer, char *cpf);
void saveUser(struct Person person, GtkWidget *windowForm);
void registerUser(GtkWidget *btn, struct RegisterFormData *data);

#endif /* REGISTRATION_H */
