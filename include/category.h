#ifndef CATEGORY_H
#define CATEGORY_H

#include <gtk/gtk.h>

/* Forward declaration */
struct UserTabFields;

void clearCombobox(GtkWidget *combobox);
void rebuildCombobox(GtkWidget *combobox);
void addCategoryToCombobox(GtkWidget *combobox);
void removeCategoryFromCombobox(GtkWidget *combobox, int pos);
void addCategory(GtkDialog *dialog, gint responseId, struct UserTabFields *data);
void addCategoryDialog(GtkWidget *btn, struct UserTabFields *data);
void deleteCategory(GtkDialog *warningWindow, gint responseId, struct UserTabFields *data);
void confirmDeleteCategory(GtkWidget *btn, struct UserTabFields *data);
void setCategoryName(GtkDialog *dialog, gint responseId, struct UserTabFields *data);
void renameCategoryDialog(GtkWidget *btn, struct UserTabFields *data);

#endif /* CATEGORY_H */
