#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <gtk/gtk.h>

/* Forward declarations */
struct UserTabFields;
struct TransactionFields;

struct Month {
    char name[20];
};

void buildFilePath(char *filePath, char *category);
void initMonths(void);
void loadTransactions(void);
void displayTransactions(int option, struct UserTabFields *data);
void displayAnnualReport(GtkDialog *dialog, gint responseId, struct UserTabFields *data);
void annualReportDialog(GtkWidget *btn, struct UserTabFields *data);
void displayMonthlyReport(GtkDialog *dialog, gint responseId, struct UserTabFields *data);
void monthlyReportDialog(GtkWidget *btn, struct UserTabFields *data);
void saveTransactions(void);
void sortTransactions(void);
void registerTransaction(GtkWidget *btn, struct TransactionFields *data);

#endif /* TRANSACTION_H */
