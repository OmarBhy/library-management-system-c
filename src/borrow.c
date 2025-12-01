#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libpq-fe.h>
#include "../include/db.h"
#include "../include/books.h"
#include "../include/users.h"
#include "../include/borrow.h"

/**
 * Borrow a book
 * Returns borrow_id on success, -1 on failure
 */
int borrow_book(int user_id, int book_id) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    // Check if user exists
    User user;
    if (users_search_by_id(user_id, &user) != 0) {
        printf("User with ID %d does not exist.\n", user_id);
        return -1;
    }
    
    // Check if book exists and has available quantity
    Book book;
    if (books_search_by_id(book_id, &book) != 0) {
        printf("Book with ID %d does not exist.\n", book_id);
        return -1;
    }
    
    if (book.quantity <= 0) {
        printf("This book is not available.\n");
        return -1;
    }
    
    // Start transaction
    PGresult *res = PQexec(conn, "BEGIN");
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to begin transaction: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    
    // Insert borrow record
    const char *paramValues[2];
    char user_id_str[16], book_id_str[16];
    
    sprintf(user_id_str, "%d", user_id);
    sprintf(book_id_str, "%d", book_id);
    paramValues[0] = user_id_str;
    paramValues[1] = book_id_str;
    
    res = PQexecParams(conn,
        "INSERT INTO borrow (user_id, book_id, borrow_date) VALUES ($1, $2, CURRENT_TIMESTAMP) RETURNING id",
        2,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to create borrow record: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return -1;
    }
    
    int borrow_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    
    // Decrease book quantity
    paramValues[0] = book_id_str;
    res = PQexecParams(conn,
        "UPDATE books SET quantity = quantity - 1 WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to update book quantity: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return -1;
    }
    PQclear(res);
    
    // Commit transaction
    res = PQexec(conn, "COMMIT");
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to commit transaction: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    
    printf("Book '%s' borrowed successfully by %s %s (Borrow ID: %d)\n", 
           book.title, user.first_name, user.last_name, borrow_id);
    return borrow_id;
}

/**
 * Return a borrowed book
 * Returns 0 on success, -1 on failure
 */
int return_book(int borrow_id) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    // Check if borrow record exists and is active
    const char *paramValues[1];
    char borrow_id_str[16];
    
    sprintf(borrow_id_str, "%d", borrow_id);
    paramValues[0] = borrow_id_str;
    
    PGresult *res = PQexecParams(conn,
        "SELECT book_id FROM borrow WHERE id = $1 AND return_date IS NULL",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to check borrow record: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    if (PQntuples(res) == 0) {
        printf("No active borrow record found with ID: %d\n", borrow_id);
        PQclear(res);
        return -1;
    }
    
    int book_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    
    // Start transaction
    res = PQexec(conn, "BEGIN");
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to begin transaction: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    
    // Update borrow record with return date
    paramValues[0] = borrow_id_str;
    res = PQexecParams(conn,
        "UPDATE borrow SET return_date = CURRENT_TIMESTAMP WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to update borrow record: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return -1;
    }
    PQclear(res);
    
    // Increase book quantity
    char book_id_str[16];
    sprintf(book_id_str, "%d", book_id);
    paramValues[0] = book_id_str;
    
    res = PQexecParams(conn,
        "UPDATE books SET quantity = quantity + 1 WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to update book quantity: %s", PQerrorMessage(conn));
        PQclear(res);
        PQexec(conn, "ROLLBACK");
        return -1;
    }
    PQclear(res);
    
    // Commit transaction
    res = PQexec(conn, "COMMIT");
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to commit transaction: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    PQclear(res);
    
    printf("Book returned successfully.\n");
    return 0;
}

/**
 * List all active borrows (not yet returned)
 * Returns 0 on success, -1 on failure
 */
int borrow_list_active(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn,
        "SELECT b.id, u.first_name, u.last_name, bk.title, b.borrow_date "
        "FROM borrow b "
        "JOIN users u ON b.user_id = u.id "
        "JOIN books bk ON b.book_id = bk.id "
        "WHERE b.return_date IS NULL "
        "ORDER BY b.borrow_date DESC");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to list active borrows: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== Active Borrows ===\n");
    printf("%-8s %-30s %-40s %-20s\n", "Borrow ID", "User", "Book", "Borrow Date");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        char user_name[256];
        sprintf(user_name, "%s %s", PQgetvalue(res, i, 1), PQgetvalue(res, i, 2));
        
        printf("%-8s %-30s %-40s %-20s\n",
            PQgetvalue(res, i, 0),  // borrow id
            user_name,              // user name
            PQgetvalue(res, i, 3),  // book title
            PQgetvalue(res, i, 4)   // borrow date
        );
    }
    
    printf("\nTotal active borrows: %d\n\n", rows);
    PQclear(res);
    return 0;
}

/**
 * List all borrow records (including returned)
 * Returns 0 on success, -1 on failure
 */
int borrow_list_all(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn,
        "SELECT b.id, u.first_name, u.last_name, bk.title, b.borrow_date, b.return_date "
        "FROM borrow b "
        "JOIN users u ON b.user_id = u.id "
        "JOIN books bk ON b.book_id = bk.id "
        "ORDER BY b.borrow_date DESC");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to list borrows: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== All Borrow Records ===\n");
    printf("%-8s %-30s %-40s %-20s %-20s\n", "Borrow ID", "User", "Book", "Borrow Date", "Return Date");
    printf("-----------------------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        char user_name[256];
        sprintf(user_name, "%s %s", PQgetvalue(res, i, 1), PQgetvalue(res, i, 2));
        
        const char *return_date = PQgetisnull(res, i, 5) ? "Not returned" : PQgetvalue(res, i, 5);
        
        printf("%-8s %-30s %-40s %-20s %-20s\n",
            PQgetvalue(res, i, 0),  // borrow id
            user_name,              // user name
            PQgetvalue(res, i, 3),  // book title
            PQgetvalue(res, i, 4),  // borrow date
            return_date             // return date
        );
    }
    
    printf("\nTotal borrow records: %d\n\n", rows);
    PQclear(res);
    return 0;
}

/**
 * List all borrows by a specific user
 * Returns 0 on success, -1 on failure
 */
int borrow_list_by_user(int user_id) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[1];
    char user_id_str[16];
    
    sprintf(user_id_str, "%d", user_id);
    paramValues[0] = user_id_str;
    
    PGresult *res = PQexecParams(conn,
        "SELECT b.id, u.first_name, u.last_name, bk.title, b.borrow_date, b.return_date "
        "FROM borrow b "
        "JOIN users u ON b.user_id = u.id "
        "JOIN books bk ON b.book_id = bk.id "
        "WHERE b.user_id = $1 "
        "ORDER BY b.borrow_date DESC",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to list user borrows: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    if (rows > 0) {
        printf("\n=== Borrow Records for %s %s ===\n", 
               PQgetvalue(res, 0, 1), PQgetvalue(res, 0, 2));
    } else {
        printf("\n=== No borrow records found for user ID: %d ===\n", user_id);
        PQclear(res);
        return 0;
    }
    
    printf("%-8s %-40s %-20s %-20s\n", "Borrow ID", "Book", "Borrow Date", "Return Date");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        const char *return_date = PQgetisnull(res, i, 5) ? "Not returned" : PQgetvalue(res, i, 5);
        
        printf("%-8s %-40s %-20s %-20s\n",
            PQgetvalue(res, i, 0),  // borrow id
            PQgetvalue(res, i, 3),  // book title
            PQgetvalue(res, i, 4),  // borrow date
            return_date             // return date
        );
    }
    
    printf("\nTotal borrow records: %d\n\n", rows);
    PQclear(res);
    return 0;
}

/**
 * Get most active borrower (user with most borrows)
 * Returns 0 on success, -1 on failure
 */
int borrow_most_active_user(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn,
        "SELECT u.id, u.first_name, u.last_name, u.email, "
        "COUNT(br.id) as total_borrows, "
        "COUNT(CASE WHEN br.return_date IS NULL THEN 1 END) as active_borrows "
        "FROM users u "
        "LEFT JOIN borrow br ON u.id = br.user_id "
        "GROUP BY u.id, u.first_name, u.last_name, u.email "
        "HAVING COUNT(br.id) > 0 "
        "ORDER BY total_borrows DESC "
        "LIMIT 10");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get active users: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    if (rows == 0) {
        printf("\nNo borrow records found.\n");
        PQclear(res);
        return 0;
    }
    
    printf("\n%-5s %-20s %-30s %-12s %-12s\n", 
           "ID", "Name", "Email", "Total Borrows", "Active Now");
    printf("--------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        char full_name[128];
        snprintf(full_name, sizeof(full_name), "%s %s", 
                 PQgetvalue(res, i, 1), PQgetvalue(res, i, 2));
        
        printf("%-5s %-20s %-30s %-12s %-12s\n",
            PQgetvalue(res, i, 0),  // id
            full_name,              // full name
            PQgetvalue(res, i, 3),  // email
            PQgetvalue(res, i, 4),  // total borrows
            PQgetvalue(res, i, 5)   // active borrows
        );
    }
    
    printf("\nShowing top %d most active borrowers.\n", rows);
    PQclear(res);
    return 0;
}

/**
 * Get borrow statistics overview
 * Returns 0 on success, -1 on failure
 */
int borrow_stats_overview(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn,
        "SELECT "
        "COUNT(*) as total_borrows, "
        "COUNT(CASE WHEN return_date IS NULL THEN 1 END) as active_borrows, "
        "COUNT(CASE WHEN return_date IS NOT NULL THEN 1 END) as returned_borrows "
        "FROM borrow");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to get borrow stats: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    if (PQntuples(res) > 0) {
        printf("\n%-30s %s\n", "Total Borrow Transactions:", PQgetvalue(res, 0, 0));
        printf("%-30s %s\n", "Currently Borrowed (Active):", PQgetvalue(res, 0, 1));
        printf("%-30s %s\n", "Returned Books:", PQgetvalue(res, 0, 2));
    }
    
    PQclear(res);
    return 0;
}
