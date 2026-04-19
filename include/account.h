#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <gtk/gtk.h>

/* Forward declaration */
struct UserTabFields;

void onLogout(void);
void updateBalanceFile(gchar *newBalance);
void updateNameFile(GtkDialog *dialog, gint responseId, GtkWidget *fieldNewName);
void changeNameDialog(GtkWidget *btn);
void deleteAccount(GtkDialog *warningWindow, gint responseId);
void confirmDeleteAccount(GtkWidget *btn, struct UserTabFields *data);

#endif /* ACCOUNT_H */
