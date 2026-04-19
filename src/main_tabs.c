#include <locale.h>
#include <stdlib.h>
#include <gtk/gtk.h>
#include <string.h>
#include "constants.h"
#include "user.h"
#include "transaction.h"
#include "category.h"
#include "account.h"
#include "gtk_helpers.h"
#include "main_tabs.h"

/* -----------------------------------------------------------------------
   External globals
----------------------------------------------------------------------- */
extern struct LoggedUser loggedUser;
extern int               categoryCount;

/* -----------------------------------------------------------------------
   Global state (owned here, exported via extern in other modules)
----------------------------------------------------------------------- */
struct Transaction *transactions;
int                 transactionCount = 0;

GtkWidget *comboboxTransactions;
GtkWidget *comboboxCategories;
GtkWidget *comboboxAccount;
GtkWidget *fieldBalance;
GtkWidget *fieldName;
GtkWidget *fieldCpf;

struct UserTabFields     *categoriesTabData;
struct TransactionFields *transactionsTabData;
struct UserTabFields     *userTabData;

/* -----------------------------------------------------------------------
   About tab
----------------------------------------------------------------------- */

GtkWidget *addAboutTab(GtkWidget *windowTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel, *labelDev, *labelNames, *bg;

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    bg = gtk_label_new(NULL);
    gtk_widget_set_size_request(bg, 1000, 1000);
    gtk_layout_put(GTK_LAYOUT(tab), bg, 0, 0);
    gtk_style_context_add_class(gtk_widget_get_style_context(bg), "about-us-bg");

    createLabel(&labelDev,   "Developed by:",
                "developers-label", 170, 160, tab);
    createLabel(&labelNames, "Gabriel Bueno - RA: 22.119.077-0\n"
                             "Thiago Soares - RA: 22.119.044-0",
                "names-label", 100, 210, tab);

    gtk_notebook_append_page(GTK_NOTEBOOK(windowTabs), tab, tabLabel);
    return tab;
}

/* -----------------------------------------------------------------------
   Categories tab
----------------------------------------------------------------------- */

GtkWidget *addCategoriesTab(GtkWidget *windowTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel, *labelCategory, *bg;
    GtkWidget *btnAdd, *btnRename, *btnRemove;

    categoriesTabData = malloc(sizeof(struct UserTabFields));

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    bg = gtk_label_new(NULL);
    gtk_widget_set_size_request(bg, 600, 500);
    gtk_layout_put(GTK_LAYOUT(tab), bg, 0, 0);
    gtk_style_context_add_class(gtk_widget_get_style_context(bg), "transactions-bg");

    createLabel(&labelCategory, "Categoria:", "category-label", 80, 140, tab);
    createCombobox(&comboboxCategories, tab, 200, 140);

    createButton(&btnAdd,    "Adicionar categoria",    80,  200, tab);
    createButton(&btnRename, "Renomear categoria", 240, 200, tab);
    createButton(&btnRemove, "Excluir categoria", 405, 200, tab);

    g_signal_connect(btnRename, "clicked", G_CALLBACK(renameCategoryDialog),  categoriesTabData);
    g_signal_connect(btnRemove, "clicked", G_CALLBACK(confirmDeleteCategory),  categoriesTabData);
    g_signal_connect(btnAdd,    "clicked", G_CALLBACK(addCategoryDialog),      categoriesTabData);

    gtk_notebook_append_page(GTK_NOTEBOOK(windowTabs), tab, tabLabel);
    return tab;
}

/* -----------------------------------------------------------------------
   Transactions tab
----------------------------------------------------------------------- */

GtkWidget *addTransactionsTab(GtkWidget *windowTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel, *labelDate, *labelTime, *labelCategory;
    GtkWidget *labelAmount, *labelType, *labelDescWidget, *bg;
    GtkWidget *fieldDay, *fieldMonth, *fieldYear;
    GtkWidget *fieldMinute, *fieldHour, *fieldAmt, *fieldDesc;
    GtkWidget *btnRegister, *radioBtnExpense, *radioBtnIncome;

    transactions        = malloc(sizeof(struct Transaction));
    transactionsTabData = malloc(sizeof(struct TransactionFields));

    loadTransactions();

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    bg = gtk_label_new(NULL);
    gtk_widget_set_size_request(bg, 600, 500);
    gtk_layout_put(GTK_LAYOUT(tab), bg, 0, 0);
    gtk_style_context_add_class(gtk_widget_get_style_context(bg), "transactions-bg");

    /* Labels */
    createLabel(&labelDate,     "Data:          /        /",  "data-label", 66,  125, tab);
    createLabel(&labelTime,     "Hora:               :",      "data-label", 360, 125, tab);
    createLabel(&labelCategory, "Categoria:",                  "data-label", 120, 170, tab);
    createLabel(&labelType,     "Tipo:",                      "data-label", 165, 205, tab);
    createLabel(&labelAmount,   "Valor R$:",                 "data-label", 70,  245, tab);
    createLabel(&labelDescWidget, "Descrição:", "data-label", 270, 245, tab);

    /* Fields */
    createField(&fieldDay,   2,  4,  "dd",   115, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldMonth, 2,  4,  "mm",   170, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldYear,  4,  8,  "aaaa", 230, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldHour,  2,  4,  "hh",   415, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldMinute,2,  4,  "mm",   490, 120, TRUE, FALSE, NULL, tab);
    createField(&fieldAmt,   12, 12, "0.00", 140, 240, TRUE, FALSE, NULL, tab);
    createField(&fieldDesc,  MAX_STR, 20, "Descreva a transação", 350, 240, TRUE, FALSE, NULL, tab);

    /* Radio buttons */
    radioBtnExpense = gtk_radio_button_new_with_label(NULL, "Despesa");
    gtk_style_context_add_class(gtk_widget_get_style_context(radioBtnExpense), "data-label");
    gtk_layout_put(GTK_LAYOUT(tab), radioBtnExpense, 220, 205);

    radioBtnIncome = gtk_radio_button_new_with_label_from_widget(
        GTK_RADIO_BUTTON(radioBtnExpense), "Receita");
    gtk_style_context_add_class(gtk_widget_get_style_context(radioBtnIncome), "data-label");
    gtk_layout_put(GTK_LAYOUT(tab), radioBtnIncome, 330, 205);

    createButton(&btnRegister, "Cadastrar transação", 230, 285, tab);
    createCombobox(&comboboxTransactions, tab, 200, 165);

    /* Pack data struct */
    transactionsTabData->fieldDay    = fieldDay;
    transactionsTabData->fieldMonth  = fieldMonth;
    transactionsTabData->fieldYear   = fieldYear;
    transactionsTabData->fieldMinute = fieldMinute;
    transactionsTabData->fieldHour   = fieldHour;
    transactionsTabData->fieldAmount = fieldAmt;
    transactionsTabData->fieldDesc   = fieldDesc;
    transactionsTabData->radioBtnExpense = radioBtnExpense;
    transactionsTabData->radioBtnIncome  = radioBtnIncome;

    g_signal_connect(btnRegister, "clicked", G_CALLBACK(registerTransaction), transactionsTabData);

    gtk_notebook_append_page(GTK_NOTEBOOK(windowTabs), tab, tabLabel);
    return tab;
}

/* -----------------------------------------------------------------------
   Combobox change handler
----------------------------------------------------------------------- */

void onCategorySelected(GtkComboBox *comboboxAcc, struct UserTabFields *data)
{
    char labelText[MAX_STR];

    if (gtk_combo_box_get_active(comboboxAcc) != 0) {
        snprintf(labelText, sizeof(labelText), "Transações em\n '%s'",
                 gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(comboboxAcc)));
        gtk_label_set_text(GTK_LABEL(data->labelTransactions), labelText);
        displayTransactions(gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxAcc)), data);
    } else {
        gtk_label_set_text(GTK_LABEL(data->labelTransactions), "Selecione\numa categoria:");
    }
}

/* -----------------------------------------------------------------------
   User tab
----------------------------------------------------------------------- */

GtkWidget *addUserTab(GtkWidget *windowTabs, char *title, GtkWidget *tab)
{
    GtkWidget *tabLabel;
    GtkWidget *labelName, *labelCpf, *labelBalance, *labelCategories, *labelTransactions, *bg;
    GtkWidget *textarea;
    GtkTextBuffer *bufferTA;
    GtkTextIter    iterTA;
    memset(&iterTA, 0, sizeof(iterTA));
    GtkWidget *btnName, *btnMonthly, *btnAnnual, *btnLogout, *btnDeleteAcc;

    userTabData = malloc(sizeof(struct UserTabFields));
    initMonths();

    tabLabel = gtk_label_new(title);
    tab      = gtk_layout_new(NULL, NULL);

    bg = gtk_label_new(NULL);
    gtk_style_context_add_class(gtk_widget_get_style_context(bg), "user-bg");
    gtk_widget_set_size_request(bg, 600, 500);
    gtk_layout_put(GTK_LAYOUT(tab), bg, 0, 0);

    createCombobox(&comboboxAccount, tab, 220, 170);

    /* Labels */
    createLabel(&labelName,        "Seu nome:",               "user-label", 120, 25,  tab);
    createLabel(&labelCpf,         "Seu CPF:",                "user-label", 135, 65,  tab);
    createLabel(&labelBalance,     "Saldo disponível: R$",    "user-label", 60,  105, tab);
    createLabel(&labelCategories,  "Categorias cadastradas:",   "user-label", 40,  155, tab);
    createLabel(&labelTransactions,"Selecione\numa categoria:",      "user-label", 100, 200, tab);
    gtk_label_set_justify(GTK_LABEL(labelTransactions), GTK_JUSTIFY_RIGHT);

    /* Fields */
    createField(&fieldName, MAX_STR, FIELD_LEN,     "Digite seu nome",    220, 40,  FALSE, TRUE, loggedUser.name,    tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(fieldName), "user-input");

    createField(&fieldCpf,  MAX_STR, FIELD_LEN + 9, "Digite seu CPF",     220, 80,  FALSE, TRUE, loggedUser.cpf,     tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(fieldCpf), "user-input");

    char balanceStr[MAX_STR];
    snprintf(balanceStr, sizeof(balanceStr), "%.2lf", loggedUser.balance);
    createField(&fieldBalance, MAX_STR, FIELD_LEN + 9, "Saldo", 220, 120, FALSE, TRUE, balanceStr, tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(fieldBalance), "user-input");

    /* Buttons */
    createButton(&btnName, NULL, 490, 40, tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(btnName), "edit-btn");

    createButton(&btnMonthly,   "Relatório Mensal",        65,  270, tab);
    createButton(&btnAnnual,    "Relatório Anual",          69,  310, tab);
    createButton(&btnLogout,    "Sair",                100,  350, tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(btnLogout), "btnLogout");

    createButton(&btnDeleteAcc, "Excluir minha conta",      48,  395, tab);
    gtk_style_context_add_class(gtk_widget_get_style_context(btnDeleteAcc), "del-acc-btn");

    /* Textarea */
    createTextarea(&textarea, &bufferTA, 320, 212, 220, 220, "textarea", FALSE, tab);

    /* Pack data struct */
    userTabData->buffer           = bufferTA;
    userTabData->iter             = iterTA;
    userTabData->labelTransactions = labelTransactions;

    /* Callbacks */
    g_signal_connect(comboboxAccount, "changed",  G_CALLBACK(onCategorySelected),   userTabData);
    g_signal_connect(btnName,         "clicked",  G_CALLBACK(changeNameDialog),      NULL);
    g_signal_connect(btnDeleteAcc,    "clicked",  G_CALLBACK(confirmDeleteAccount),  NULL);
    g_signal_connect(btnMonthly,      "clicked",  G_CALLBACK(monthlyReportDialog),   userTabData);
    g_signal_connect(btnAnnual,       "clicked",  G_CALLBACK(annualReportDialog),    userTabData);
    g_signal_connect(btnLogout,       "clicked",  G_CALLBACK(onLogout),              NULL);

    gtk_notebook_append_page(GTK_NOTEBOOK(windowTabs), tab, tabLabel);
    return tab;
}
