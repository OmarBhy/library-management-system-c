#ifndef BOOKS_H
#define BOOKS_H

// Book structure
typedef struct {
    int id;
    char title[256];
    char author[128];
    int year;
    char genre[64];
    int quantity;
} Book;

// Book management functions
int books_add(const char *title, const char *author, int year, const char *genre, int quantity);
int books_list(void);
int books_update(int book_id, const char *title, const char *author, int year, const char *genre, int quantity);
int books_delete(int book_id);
int books_search_by_id(int book_id, Book *book);
int books_search_by_title(const char *title);  // Returns number of results found

// Statistics functions
int books_stats_by_genre(void);
int books_total_quantity(void);
int books_most_popular(void);

#endif // BOOKS_H
