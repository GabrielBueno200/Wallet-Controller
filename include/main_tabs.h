#ifndef MAIN_TABS_H
#define MAIN_TABS_H

#include <gtk/gtk.h>
#include "constants.h"

/* Forward declaration — full definition is in user.h */
struct UserCategory;

/* Fields bundle passed to user-tab callbacks */
struct UserTabFields {
    GtkTextBuffer *buffer;
    GtkTextIter    iter;
    GtkWidget     *labelTransactions;
    GtkWidget     *fieldDialog;
};

/* Fields bundle passed to transaction-tab callbacks */
struct TransactionFields {
    GtkWidget *fieldDay;
    GtkWidget *fieldMonth;
    GtkWidget *fieldYear;
    GtkWidget *fieldMinute;
    GtkWidget *fieldHour;
    GtkWidget *fieldAmount;
    GtkWidget *fieldDesc;
    GtkWidget *radioBtnExpense;
    GtkWidget *radioBtnIncome;
};

/* A single financial transaction record */
struct Transaction {
    int   date[3];              /* [day, month, year] */
    int   time[2];              /* [hour, minute]     */
    double amount;
    char  description[MAX_DESC];
    struct UserCategory *category;
};

GtkWidget *addAboutTab(GtkWidget *windowTabs, char *title, GtkWidget *tab);
GtkWidget *addCategoriesTab(GtkWidget *windowTabs, char *title, GtkWidget *tab);
GtkWidget *addTransactionsTab(GtkWidget *windowTabs, char *title, GtkWidget *tab);
void       onCategorySelected(GtkComboBox *comboboxAccount, struct UserTabFields *data);
GtkWidget *addUserTab(GtkWidget *windowTabs, char *title, GtkWidget *tab);

#endif /* MAIN_TABS_H */
