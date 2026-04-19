#include <locale.h>
#include <gtk/gtk.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include "constants.h"
#include "platform.h"
#include "main_tabs.h"
#include "user.h"
#include "account.h"
#include "gtk_helpers.h"
#include "transaction.h"

/* -----------------------------------------------------------------------
   External globals (defined in other modules)
----------------------------------------------------------------------- */
extern struct LoggedUser  loggedUser;
extern int                categoryCount;
extern struct Transaction *transactions;
extern int                transactionCount;
extern GtkWidget          *comboboxTransactions;
extern GtkWidget          *comboboxCategories;
extern GtkWidget          *comboboxAccount;
extern GtkWidget          *fieldBalance;
extern GtkWidget          *window;

struct Month months[12];

/* -----------------------------------------------------------------------
   Helpers
----------------------------------------------------------------------- */

/* Populate the months array with English names */
void initMonths(void)
{
    strcpy(months[0].name,  "Janeiro");   strcpy(months[1].name,  "Fevereiro");
    strcpy(months[2].name,  "Março");     strcpy(months[3].name,  "Abril");
    strcpy(months[4].name,  "Maio");       strcpy(months[5].name,  "Junho");
    strcpy(months[6].name,  "Julho");      strcpy(months[7].name,  "Agosto");
    strcpy(months[8].name,  "Setembro"); strcpy(months[9].name,  "Outubro");
    strcpy(months[10].name, "Novembro");  strcpy(months[11].name, "Dezembro");
}

/* Build the path "<cpf>/<category>.txt" */
void buildFilePath(char *filePath, char *category)
{
    snprintf(filePath, MAX_STR, "%s" PATH_SEP "%s.txt", loggedUser.cpf, category);
}

/* -----------------------------------------------------------------------
   Load / display transactions
----------------------------------------------------------------------- */

/* Read all category files and populate the transactions dynamic array */
void loadTransactions(void)
{
    FILE *categoryFile;
    char  filePath[MAX_STR];
    char  line[MAX_STR];

    int day, month, year, hour, minute;
    double amount;
    char description[MAX_DESC];

    int i;
    for (i = 0; i < categoryCount; i++) {
        buildFilePath(filePath, loggedUser.categories[i].name);
        categoryFile = fopen(filePath, "r");
        if (!categoryFile) continue;

        int lineCount = 1; /* reset per file */

        while (fgets(line, sizeof(line), categoryFile) != NULL) {
            if (lineCount % 2 == 1) {
                sscanf(line, "%d %*c %d %*c %d   %*s  %d %*c %d   %*c  %*s %*s %lf",
                       &day, &month, &year, &hour, &minute, &amount);
            } else {
                snprintf(description, sizeof(description), "%s", line);
                /* Strip trailing newline */
                size_t len = strlen(description);
                if (len > 0 && description[len - 1] == '\n')
                    description[len - 1] = '\0';
            }

            if (lineCount % 2 == 0) {
                transactions = realloc(transactions,
                                       sizeof(struct Transaction) * (transactionCount + 1));

                transactions[transactionCount].date[0]  = day;
                transactions[transactionCount].date[1]  = month;
                transactions[transactionCount].date[2]  = year;
                transactions[transactionCount].time[0]  = hour;
                transactions[transactionCount].time[1]  = minute;
                transactions[transactionCount].amount   = amount;
                snprintf(transactions[transactionCount].description,
                         sizeof(transactions[transactionCount].description),
                         "%s", description);
                transactions[transactionCount].category = &loggedUser.categories[i];

                transactionCount++;
            }

            lineCount++;
        }

        fclose(categoryFile);
    }
}

/* Display transactions for the selected category in the textarea */
void displayTransactions(int option, struct UserTabFields *data)
{
    char entry[MAX_DESC];

    clearTextBuffer(data->buffer);

    int j;
    for (j = 0; j < transactionCount; j++) {
        if (strcmp(transactions[j].category->name,
                   loggedUser.categories[option - 1].name) == 0)
        {
            snprintf(entry, sizeof(entry),
                     "%d/%d/%d às %d:%d - Total: R$ %.2f\nDescrição: %s\n\n",
                     transactions[j].date[0], transactions[j].date[1],
                     transactions[j].date[2], transactions[j].time[0],
                     transactions[j].time[1], transactions[j].amount,
                     transactions[j].description);

            appendToTextarea(&data->buffer, &data->iter, entry);
        }
    }
}

/* -----------------------------------------------------------------------
   Annual report
----------------------------------------------------------------------- */

void displayAnnualReport(GtkDialog *dialog, gint responseId, struct UserTabFields *data)
{
    int year;
    sscanf(gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(data->fieldDialog)),
           "%d", &year);
    gtk_widget_destroy(GTK_WIDGET(dialog));

    int  monthIdx, i, j, monthCount;
    char header[MAX_STR];
    char categoryLine[MAX_STR];
    char monthLine[MAX_STR];
    char detail[MAX_DESC];
    char msg[MAX_STR];

    clearTextBuffer(data->buffer);

    /* Print bottom-up (textarea inserts from bottom to top) */
    for (monthIdx = 11; monthIdx >= 0; monthIdx--) {
        for (i = 0; i < categoryCount; i++) {
            monthCount = 0;

            for (j = 0; j < transactionCount; j++) {
                if (strcmp(transactions[j].category->name,
                           loggedUser.categories[i].name) == 0
                    && transactions[j].date[1] == monthIdx + 1
                    && transactions[j].date[2] == year)
                {
                    snprintf(detail, sizeof(detail),
                             "\n%d/%d/%d às %d:%d - Total: R$ %.2f\nDescrição: %s\n",
                             transactions[j].date[0], transactions[j].date[1],
                             transactions[j].date[2], transactions[j].time[0],
                             transactions[j].time[1], transactions[j].amount,
                             transactions[j].description);
                    monthCount++;
                    appendToTextarea(&data->buffer, &data->iter, detail);
                }
            }

            if (monthCount == 0) {
                snprintf(msg, sizeof(msg),
                         "\n   Nenhuma transação no mês %d\n", monthIdx + 1);
                appendToTextarea(&data->buffer, &data->iter, msg);
            }

            snprintf(categoryLine, sizeof(categoryLine),
                     "\n--------------------------------------------\n"
                     "                   %s\n"
                     "--------------------------------------------",
                     loggedUser.categories[i].name);
            appendToTextarea(&data->buffer, &data->iter, categoryLine);
        }

        snprintf(monthLine, sizeof(monthLine),
                 "\n\n\n\n==================================\n"
                 "                                 %s\n"
                 "==================================",
                 months[monthIdx].name);
        appendToTextarea(&data->buffer, &data->iter, monthLine);
    }

    snprintf(header, sizeof(header),
             "======================================\n"
             "  RELATÓRIO ANUAL DE TRANSAÇÕES - %d\n"
             "======================================",
             year);
    appendToTextarea(&data->buffer, &data->iter, header);
}

void annualReportDialog(GtkWidget *btn, struct UserTabFields *data)
{
    GtkWidget *dialog, *area, *combobox, *label;

    dialog = gtk_dialog_new_with_buttons("Seleção de Ano",
                                         GTK_WINDOW(window),
                                         GTK_DIALOG_MODAL,
                                         "OK", GTK_RESPONSE_OK,
                                         NULL);

    area    = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    label   = gtk_label_new("Selecione o ano:");
    combobox = gtk_combo_box_text_new();

    /* Dynamic year range: current year - 10 to current year + 5 */
    time_t    t       = time(NULL);
    struct tm *tmInfo = localtime(&t);
    int currentYear   = 1900 + tmInfo->tm_year;
    int i;
    char yearStr[8];

    for (i = currentYear - 10; i <= currentYear + 5; i++) {
        snprintf(yearStr, sizeof(yearStr), "%d", i);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combobox), yearStr);
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox), 10); /* pre-select current year */

    gtk_container_add(GTK_CONTAINER(area), label);
    gtk_container_add(GTK_CONTAINER(area), combobox);
    gtk_widget_show_all(dialog);

    data->fieldDialog = combobox;
    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(displayAnnualReport), data);
}

/* -----------------------------------------------------------------------
   Monthly report
----------------------------------------------------------------------- */

void displayMonthlyReport(GtkDialog *dialog, gint responseId, struct UserTabFields *data)
{
    int month;
    sscanf(gtk_combo_box_text_get_active_text(GTK_COMBO_BOX_TEXT(data->fieldDialog)),
           "%d", &month);
    gtk_widget_destroy(GTK_WIDGET(dialog));

    int  i, j, monthCount;
    char header[MAX_STR];
    char categoryLine[MAX_STR];
    char detail[MAX_DESC];
    char msg[MAX_STR];

    clearTextBuffer(data->buffer);

    for (i = 0; i < categoryCount; i++) {
        monthCount = 0;

        for (j = 0; j < transactionCount; j++) {
            if (strcmp(transactions[j].category->name,
                       loggedUser.categories[i].name) == 0
                && transactions[j].date[1] == month)
            {
                snprintf(detail, sizeof(detail),
                         "\n%d/%d/%d às %d:%d - Total: R$ %.2f\nDescription: %s\n",
                         transactions[j].date[0], transactions[j].date[1],
                         transactions[j].date[2], transactions[j].time[0],
                         transactions[j].time[1], transactions[j].amount,
                         transactions[j].description);
                monthCount++;
                appendToTextarea(&data->buffer, &data->iter, detail);
            }
        }

        if (monthCount == 0) {
            snprintf(msg, sizeof(msg),
                     "\n   Nenhuma transação no mês %d\n", month);
            appendToTextarea(&data->buffer, &data->iter, msg);
        }

        snprintf(categoryLine, sizeof(categoryLine),
                 "\n\n--------------------------------------------\n"
                 "              %s\n"
                 "--------------------------------------------",
                 loggedUser.categories[i].name);
        appendToTextarea(&data->buffer, &data->iter, categoryLine);
    }

    snprintf(header, sizeof(header),
             "==========================================\n"
             " RELATÓRIO DE TRANSAÇÕES MENSAL - %s\n"
             "==========================================",
             months[month - 1].name);
    appendToTextarea(&data->buffer, &data->iter, header);
}

void monthlyReportDialog(GtkWidget *btn, struct UserTabFields *data)
{
    GtkWidget *dialog, *area, *combobox, *label;

    dialog = gtk_dialog_new_with_buttons("Seleção de mês",
                                         GTK_WINDOW(window),
                                         GTK_DIALOG_MODAL,
                                         "OK", GTK_RESPONSE_OK,
                                         NULL);

    area     = gtk_dialog_get_content_area(GTK_DIALOG(dialog));
    label    = gtk_label_new("Selecione o mês:");
    combobox = gtk_combo_box_text_new();

    char monthStr[4];
    int  i;
    for (i = 1; i <= 12; i++) {
        snprintf(monthStr, sizeof(monthStr), "%d", i);
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(combobox), monthStr);
    }

    gtk_combo_box_set_active(GTK_COMBO_BOX(combobox), 0);

    gtk_container_add(GTK_CONTAINER(area), label);
    gtk_container_add(GTK_CONTAINER(area), combobox);
    gtk_widget_show_all(dialog);

    data->fieldDialog = combobox;
    g_signal_connect(GTK_DIALOG(dialog), "response",
                     G_CALLBACK(displayMonthlyReport), data);
}

/* -----------------------------------------------------------------------
   Sort and save
----------------------------------------------------------------------- */

/* Bubble-sort transactions ascending by date (year → month → day) */
void sortTransactions(void)
{
    int i, j;
    struct Transaction aux;

    for (i = 0; i < transactionCount; i++) {
        for (j = i + 1; j < transactionCount; j++) {
            aux = transactions[j];

            if (transactions[i].date[2] > transactions[j].date[2]) {
                transactions[j] = transactions[i];
                transactions[i] = aux;
            } else if (transactions[i].date[2] == transactions[j].date[2]) {
                if (transactions[i].date[1] > transactions[j].date[1]) {
                    transactions[j] = transactions[i];
                    transactions[i] = aux;
                } else if (transactions[i].date[1] == transactions[j].date[1]) {
                    if (transactions[i].date[0] > transactions[j].date[0]) {
                        transactions[j] = transactions[i];
                        transactions[i] = aux;
                    }
                }
            }
        }
    }
}

/* Persist all transactions back to their category files */
void saveTransactions(void)
{
    sortTransactions();

    FILE *categoryFile;
    char  filePath[MAX_STR];
    int   i, j;

    for (i = 0; i < categoryCount; i++) {
        buildFilePath(filePath, loggedUser.categories[i].name);
        categoryFile = fopen(filePath, "w");

        for (j = 0; j < transactionCount; j++) {
            if (strcmp(transactions[j].category->name,
                       loggedUser.categories[i].name) == 0)
            {
                int day    = transactions[j].date[0];
                int month  = transactions[j].date[1];
                int year   = transactions[j].date[2];
                int hour   = transactions[j].time[0];
                int minute = transactions[j].time[1];
                double amt = transactions[j].amount;

                fprintf(categoryFile, "%d / %d / %d as %d : %d - Total: R$ %.2f\n",
                        day, month, year, hour, minute, amt);
                fprintf(categoryFile, "%s\n", transactions[j].description);
            }
        }

        fclose(categoryFile);
    }
}

/* -----------------------------------------------------------------------
   Register transaction
----------------------------------------------------------------------- */

void registerTransaction(GtkWidget *btn, struct TransactionFields *data)
{
    transactionCount++;
    transactions = realloc(transactions, sizeof(struct Transaction) * transactionCount);

    int option = gtk_combo_box_get_active(GTK_COMBO_BOX(comboboxTransactions));
    transactions[transactionCount - 1].category = &loggedUser.categories[option - 1];

    /* Date */
    int day, month, year;
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldDay)),   "%d", &day);
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldMonth)), "%d", &month);
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldYear)),  "%d", &year);
    transactions[transactionCount - 1].date[0] = day;
    transactions[transactionCount - 1].date[1] = month;
    transactions[transactionCount - 1].date[2] = year;

    /* Time */
    int hour, minute;
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldHour)),   "%d", &hour);
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldMinute)), "%d", &minute);
    transactions[transactionCount - 1].time[0] = hour;
    transactions[transactionCount - 1].time[1] = minute;

    /* Amount */
    double amount;
    sscanf(gtk_entry_get_text(GTK_ENTRY(data->fieldAmount)), "%lf", &amount);

    /* Description */
    snprintf(transactions[transactionCount - 1].description,
             sizeof(transactions[transactionCount - 1].description),
             "%s", gtk_entry_get_text(GTK_ENTRY(data->fieldDesc)));

    /* Expense or income? */
    char msg[MAX_STR];
    char balanceStr[MAX_STR];
    if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(data->radioBtnExpense))) {
        /* Expense */
        snprintf(msg, sizeof(msg),
                 "Transação registrada!\nSaldo caiu de %.2f para %.2f",
                 loggedUser.balance, loggedUser.balance - amount);
        showWarningDialog(window, msg);

        snprintf(balanceStr, sizeof(balanceStr), "%.2f", loggedUser.balance - amount);
        gtk_entry_set_text(GTK_ENTRY(fieldBalance), balanceStr);
        loggedUser.balance -= amount;
        transactions[transactionCount - 1].amount = -amount;
    } else if (gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(data->radioBtnIncome))) {
        /* Income */
        snprintf(msg, sizeof(msg),
                 "Transação registrada!\nSaldo aumentou de %.2f para %.2f",
                 loggedUser.balance, loggedUser.balance + amount);
        showWarningDialog(window, msg);

        snprintf(balanceStr, sizeof(balanceStr), "%.2f", loggedUser.balance + amount);
        gtk_entry_set_text(GTK_ENTRY(fieldBalance), balanceStr);
        loggedUser.balance += amount;
        transactions[transactionCount - 1].amount = amount;
    } else {
        showWarningDialog(window, "Selecione o tipo de transação (Despesa ou Receita)");
        return;
    }

    updateBalanceFile(balanceStr);
    saveTransactions();
}
