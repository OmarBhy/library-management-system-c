#ifndef UI_H
#define UI_H

// UI utility functions
void clear_screen(void);
void pause_screen(void);
void print_header(const char *title);
void print_separator(void);
int get_int_input(const char *prompt, int *value);
int get_string_input(const char *prompt, char *buffer, size_t size);

// Main UI entry point
void ui_start(void);

// Menu handlers
void ui_main_menu(void);
void ui_books_menu(void);
void ui_users_menu(void);
void ui_borrow_menu(void);
void ui_statistics_menu(void);

// Book operations
void ui_add_book(void);
void ui_list_books(void);
void ui_search_books(void);
void ui_update_book(void);
void ui_delete_book(void);

// User operations
void ui_add_user(void);
void ui_list_users(void);
void ui_search_users(void);

// Borrow operations
void ui_borrow_book(void);
void ui_return_book(void);
void ui_list_active_borrows(void);
void ui_list_all_borrows(void);
void ui_list_borrows_by_user(void);

// Statistics operations
void ui_library_overview(void);
void ui_books_by_genre(void);
void ui_most_popular_books(void);
void ui_most_active_borrowers(void);
void ui_borrow_statistics(void);

#endif // UI_H
