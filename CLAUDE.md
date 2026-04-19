# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build & Run

**Dependency:** GTK3 must be installed (`sudo apt-get install -y libgtk-3-dev`).

**Compile:**
```bash
make
```

**Run** (requires a display, must run from project root):
```bash
DISPLAY=:0 ./wallet-controller
```

**Clean:**
```bash
make clean
```

The binary must be run from the project root — it loads `assets/style.css` using a relative path.

---

## Project Structure

```
Wallet-Controller/
├── src/                 Source files (.c)
│   ├── main.c           Entry point; creates main notebook window
│   ├── auth_window.c    Login/signup window (showAuthWindow)
│   ├── auth_form.c      Login and Register tab contents
│   ├── main_tabs.c      Four main app tabs (User, Transactions, Categories, About)
│   ├── user.c           Login logic, LoggedUser session state
│   ├── registration.c   User registration logic
│   ├── transaction.c    Transaction CRUD and reports
│   ├── category.c       Category management
│   ├── account.c        Account actions (name change, delete, logout)
│   └── gtk_helpers.c    GTK widget factory helpers
├── include/             Header files (.h)
│   ├── constants.h      MAX_STR (100), MAX_DESC (200), FIELD_LEN (40)
│   ├── platform.h       OS_MKDIR, OS_RMDIR, PATH_SEP (cross-platform)
│   ├── user.h           struct LoggedUser, struct UserCategory
│   ├── registration.h   struct Person
│   ├── auth_form.h      struct RegisterFormData, struct LoginFormData
│   ├── main_tabs.h      struct UserTabFields, struct TransactionFields, struct Transaction
│   ├── transaction.h    struct Month
│   ├── category.h
│   ├── account.h
│   ├── gtk_helpers.h
│   ├── auth_window.h
│   └── main.h
├── assets/
│   ├── style.css        All GTK CSS styles
│   └── images/
│       ├── bg_user.png          Background for user tab
│       ├── bg_about.png         Background for about tab
│       ├── bg_transactions.png  Background for transactions/categories tabs
│       └── icon_edit.png        Edit button icon
└── Makefile
```

---

## Architecture

**Application flow:**
1. `main()` initialises GTK, calls `showAuthWindow()` (login/signup modal loop).
2. On successful login, `validateLogin()` populates the global `struct LoggedUser loggedUser` (in `user.c`) and sets `isLoggedIn = 1`.
3. `main()` then builds the main window via `createMainWindowTabs()`, which adds four notebook tabs.

**Key global state** (all in `src/main_tabs.c` or `src/user.c`):
- `struct LoggedUser loggedUser` — session: name, cpf, password, balance, categories[]
- `int categoryCount` — length of `loggedUser.categories`
- `struct Transaction *transactions` — dynamic array of all loaded transactions
- `int transactionCount` — length of `transactions`
- `GtkWidget *window` — main window anchor for dialogs
- `GtkWidget *comboboxTransactions / comboboxCategories / comboboxAccount` — shared comboboxes

**Persistence model** (flat files, relative to the working directory):
- `<cpf>/conta.txt` — line 1: name, line 2: password, line 3: balance
- `<cpf>/<CategoryName>.txt` — one file per category; each pair of lines is one transaction

**Cross-platform:** Use `OS_MKDIR`, `OS_RMDIR`, `PATH_SEP` from `platform.h` instead of raw `mkdir`/`rmdir`/`"/"`.

**Naming conventions:** camelCase for functions and variables; PascalCase for struct type names.

---

## Module Responsibilities

| File | Role |
|---|---|
| `user.c/.h` | `validateLogin`, `setLoggedUser`, `findUserByCpf`, `stripNewline`; owns `loggedUser` and `categoryCount` globals |
| `registration.c/.h` | `registerUser`, `saveUser`, `createUserDirectory`, `storeCategories` |
| `transaction.c/.h` | `loadTransactions`, `saveTransactions`, `registerTransaction`, `displayTransactions`, `annualReportDialog`, `monthlyReportDialog`, `buildFilePath` |
| `category.c/.h` | `addCategoryDialog`, `confirmDeleteCategory`, `renameCategoryDialog`; updates all three comboboxes |
| `account.c/.h` | `onLogout`, `updateBalanceFile`, `changeNameDialog`, `confirmDeleteAccount` |
| `gtk_helpers.c/.h` | Widget factories: `createLabel`, `createField`, `createButton`, `createCombobox`, `createTextarea`; also `showWarningDialog`, `loadCss` |
| `main_tabs.c/.h` | Builds four notebook tabs; owns `transactions`, `transactionCount`, and all `GtkWidget *combobox*` globals |
| `auth_form.c/.h` | Builds Login and Register tabs; owns `RegisterFormData` and `LoginFormData` globals |
| `auth_window.c/.h` | `showAuthWindow` — login/signup modal window lifecycle |
