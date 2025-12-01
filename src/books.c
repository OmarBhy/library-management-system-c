#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libpq-fe.h>
#include "../include/db.h"
#include "../include/books.h"

/**
 * Add a new book to the database
 * Returns book_id on success, -1 on failure
 */
int books_add(const char *title, const char *author, int year, const char *genre, int quantity) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[5];
    char year_str[16], quantity_str[16];
    
    sprintf(year_str, "%d", year);
    sprintf(quantity_str, "%d", quantity);
    paramValues[0] = title;
    paramValues[1] = author;
    paramValues[2] = year_str;
    paramValues[3] = genre;
    paramValues[4] = quantity_str;
    
    PGresult *res = PQexecParams(conn,
        "INSERT INTO books (title, author, year, genre, quantity) VALUES ($1, $2, $3, $4, $5) RETURNING id",
        5,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to add book: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int book_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    
    printf("Book added successfully with ID: %d\n", book_id);
    return book_id;
}

/**
 * List all books in the database
 * Returns 0 on success, -1 on failure
 */
int books_list(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn, "SELECT id, title, author, year, genre, quantity FROM books ORDER BY id");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to list books: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== Books List ===\n");
    printf("%-5s %-40s %-30s %-6s %-20s %-8s\n", "ID", "Title", "Author", "Year", "Genre", "Quantity");
    printf("-----------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-5s %-40s %-30s %-6s %-20s %-8s\n",
            PQgetvalue(res, i, 0),  // id
            PQgetvalue(res, i, 1),  // title
            PQgetvalue(res, i, 2),  // author
            PQgetvalue(res, i, 3),  // year
            PQgetvalue(res, i, 4),  // genre
            PQgetvalue(res, i, 5)   // quantity
        );
    }
    
    printf("\nTotal books: %d\n\n", rows);
    PQclear(res);
    return 0;
}

/**
 * Update a book's information
 * Returns 0 on success, -1 on failure
 */
int books_update(int book_id, const char *title, const char *author, int year, const char *genre, int quantity) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[6];
    char book_id_str[16], year_str[16], quantity_str[16];
    
    sprintf(book_id_str, "%d", book_id);
    sprintf(year_str, "%d", year);
    sprintf(quantity_str, "%d", quantity);
    
    paramValues[0] = title;
    paramValues[1] = author;
    paramValues[2] = year_str;
    paramValues[3] = genre;
    paramValues[4] = quantity_str;
    paramValues[5] = book_id_str;
    
    PGresult *res = PQexecParams(conn,
        "UPDATE books SET title = $1, author = $2, year = $3, genre = $4, quantity = $5 WHERE id = $6",
        6,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to update book: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows_affected = atoi(PQcmdTuples(res));
    PQclear(res);
    
    if (rows_affected == 0) {
        printf("No book found with ID: %d\n", book_id);
        return -1;
    }
    
    printf("Book updated successfully.\n");
    return 0;
}

/**
 * Delete a book from the database
 * Returns 0 on success, -1 on failure
 */
int books_delete(int book_id) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[1];
    char book_id_str[16];
    
    sprintf(book_id_str, "%d", book_id);
    paramValues[0] = book_id_str;
    
    PGresult *res = PQexecParams(conn,
        "DELETE FROM books WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to delete book: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows_affected = atoi(PQcmdTuples(res));
    PQclear(res);
    
    if (rows_affected == 0) {
        printf("No book found with ID: %d\n", book_id);
        return -1;
    }
    
    printf("Book deleted successfully.\n");
    return 0;
}

/**
 * Search for a book by ID
 * Returns 0 on success, -1 on failure
 */
int books_search_by_id(int book_id, Book *book) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[1];
    char book_id_str[16];
    
    sprintf(book_id_str, "%d", book_id);
    paramValues[0] = book_id_str;
    
    PGresult *res = PQexecParams(conn,
        "SELECT id, title, author, year, genre, quantity FROM books WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to search book: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    if (PQntuples(res) == 0) {
        PQclear(res);
        return -1;
    }
    
    if (book != NULL) {
        book->id = atoi(PQgetvalue(res, 0, 0));
        strncpy(book->title, PQgetvalue(res, 0, 1), sizeof(book->title) - 1);
        strncpy(book->author, PQgetvalue(res, 0, 2), sizeof(book->author) - 1);
        book->year = atoi(PQgetvalue(res, 0, 3));
        strncpy(book->genre, PQgetvalue(res, 0, 4), sizeof(book->genre) - 1);
        book->quantity = atoi(PQgetvalue(res, 0, 5));
    }
    
    PQclear(res);
    return 0;
}

/**
 * Search for books by title (partial match)
 * Returns 0 on success, -1 on failure
 */
int books_search_by_title(const char *title) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    char pattern[512];
    sprintf(pattern, "%%%s%%", title);
    
    const char *paramValues[1];
    paramValues[0] = pattern;
    
    PGresult *res = PQexecParams(conn,
        "SELECT id, title, author, year, genre, quantity FROM books WHERE title ILIKE $1 ORDER BY id",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to search books: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== Search Results ===\n");
    printf("%-5s %-40s %-30s %-6s %-20s %-8s\n", "ID", "Title", "Author", "Year", "Genre", "Quantity");
    printf("-----------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-5s %-40s %-30s %-6s %-20s %-8s\n",
            PQgetvalue(res, i, 0),
            PQgetvalue(res, i, 1),
            PQgetvalue(res, i, 2),
            PQgetvalue(res, i, 3),
            PQgetvalue(res, i, 4),
            PQgetvalue(res, i, 5)
        );
    }
    
    printf("\nTotal books found: %d\n\n", rows);
    PQclear(res);
    return rows;
}

/**
 * Get statistics: Most popular genre
 * Returns 0 on success, -1 on failure
 */
int books_stats_by_genre(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn, 
        "SELECT genre, COUNT(*) as book_count, SUM(quantity) as total_copies "
        "FROM books "
        "GROUP BY genre "
        "ORDER BY book_count DESC, total_copies DESC");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get genre statistics: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    if (rows == 0) {
        printf("\nNo books found in database.\n");
        PQclear(res);
        return 0;
    }
    
    printf("\n%-30s %-15s %-15s\n", "Genre", "Book Titles", "Total Copies");
    printf("------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-30s %-15s %-15s\n",
            PQgetvalue(res, i, 0),
            PQgetvalue(res, i, 1),
            PQgetvalue(res, i, 2)
        );
    }
    
    printf("\nTotal genres: %d\n", rows);
    PQclear(res);
    return 0;
}

/**
 * Get total quantity of all books
 * Returns total quantity, -1 on failure
 */
int books_total_quantity(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn, 
        "SELECT COUNT(*) as title_count, COALESCE(SUM(quantity), 0) as total_copies FROM books");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get total quantity: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    if (PQntuples(res) > 0) {
        int title_count = atoi(PQgetvalue(res, 0, 0));
        int total_copies = atoi(PQgetvalue(res, 0, 1));
        
        printf("\n%-30s %d\n", "Total Book Titles:", title_count);
        printf("%-30s %d\n", "Total Copies in Library:", total_copies);
        
        PQclear(res);
        return total_copies;
    }
    
    PQclear(res);
    return 0;
}

/**
 * Get most borrowed books
 * Returns 0 on success, -1 on failure
 */
int books_most_popular(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn,
        "SELECT b.title, b.author, b.genre, COUNT(br.id) as borrow_count "
        "FROM books b "
        "LEFT JOIN borrow br ON b.id = br.book_id "
        "GROUP BY b.id, b.title, b.author, b.genre "
        "HAVING COUNT(br.id) > 0 "
        "ORDER BY borrow_count DESC "
        "LIMIT 10");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get popular books: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    if (rows == 0) {
        printf("\nNo borrow history found.\n");
        PQclear(res);
        return 0;
    }
    
    printf("\n%-40s %-30s %-20s %-10s\n", "Title", "Author", "Genre", "Borrows");
    printf("----------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-40s %-30s %-20s %-10s\n",
            PQgetvalue(res, i, 0),
            PQgetvalue(res, i, 1),
            PQgetvalue(res, i, 2),
            PQgetvalue(res, i, 3)
        );
    }
    
    printf("\nShowing top %d most borrowed books.\n", rows);
    PQclear(res);
    return 0;
}
