#ifndef BORROW_H
#define BORROW_H

// Borrow structure
typedef struct {
    int id;
    int user_id;
    int book_id;
    char borrow_date[32];
    char return_date[32];
} Borrow;

// Borrow management functions
int borrow_book(int user_id, int book_id);
int return_book(int borrow_id);
int borrow_list_active(void);
int borrow_list_all(void);
int borrow_list_by_user(int user_id);

// Statistics functions
int borrow_most_active_user(void);
int borrow_stats_overview(void);

#endif // BORROW_H
