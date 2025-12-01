#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libpq-fe.h>
#include "../include/db.h"
#include "../include/users.h"

/**
 * Add a new user to the database
 * Returns user_id on success, -1 on failure
 */
int users_add(const char *first_name, const char *last_name, const char *email) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[3];
    paramValues[0] = first_name;
    paramValues[1] = last_name;
    paramValues[2] = email;
    
    PGresult *res = PQexecParams(conn,
        "INSERT INTO users (first_name, last_name, email) VALUES ($1, $2, $3) RETURNING id",
        3,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to add user: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int user_id = atoi(PQgetvalue(res, 0, 0));
    PQclear(res);
    
    printf("User added successfully with ID: %d\n", user_id);
    return user_id;
}

/**
 * List all users in the database
 * Returns 0 on success, -1 on failure
 */
int users_list(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn, "SELECT id, first_name, last_name, email FROM users ORDER BY id");
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to list users: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== Users List ===\n");
    printf("%-5s %-20s %-20s %-40s\n", "ID", "First Name", "Last Name", "Email");
    printf("-------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-5s %-20s %-20s %-40s\n",
            PQgetvalue(res, i, 0),  // id
            PQgetvalue(res, i, 1),  // first_name
            PQgetvalue(res, i, 2),  // last_name
            PQgetvalue(res, i, 3)   // email
        );
    }
    
    printf("\nTotal users: %d\n\n", rows);
    PQclear(res);
    return 0;
}

/**
 * Search for a user by ID
 * Returns 0 on success, -1 on failure
 */
int users_search_by_id(int user_id, User *user) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    const char *paramValues[1];
    char user_id_str[16];
    
    sprintf(user_id_str, "%d", user_id);
    paramValues[0] = user_id_str;
    
    PGresult *res = PQexecParams(conn,
        "SELECT id, first_name, last_name, email FROM users WHERE id = $1",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to search user: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    if (PQntuples(res) == 0) {
        PQclear(res);
        return -1;
    }
    
    if (user != NULL) {
        user->id = atoi(PQgetvalue(res, 0, 0));
        strncpy(user->first_name, PQgetvalue(res, 0, 1), sizeof(user->first_name) - 1);
        strncpy(user->last_name, PQgetvalue(res, 0, 2), sizeof(user->last_name) - 1);
        strncpy(user->email, PQgetvalue(res, 0, 3), sizeof(user->email) - 1);
    }
    
    PQclear(res);
    return 0;
}

/**
 * Search for users by email (partial match)
 * Returns 0 on success, -1 on failure
 */
int users_search_by_email(const char *email) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    char pattern[512];
    sprintf(pattern, "%%%s%%", email);
    
    const char *paramValues[1];
    paramValues[0] = pattern;
    
    PGresult *res = PQexecParams(conn,
        "SELECT id, first_name, last_name, email FROM users WHERE email ILIKE $1 ORDER BY id",
        1,
        NULL,
        paramValues,
        NULL,
        NULL,
        0);
    
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        fprintf(stderr, "Failed to search users: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    int rows = PQntuples(res);
    
    printf("\n=== Search Results ===\n");
    printf("%-5s %-20s %-20s %-40s\n", "ID", "First Name", "Last Name", "Email");
    printf("-------------------------------------------------------------------------------------\n");
    
    for (int i = 0; i < rows; i++) {
        printf("%-5s %-20s %-20s %-40s\n",
            PQgetvalue(res, i, 0),
            PQgetvalue(res, i, 1),
            PQgetvalue(res, i, 2),
            PQgetvalue(res, i, 3)
        );
    }
    
    printf("\nTotal users found: %d\n\n", rows);
    PQclear(res);
    return rows;
}
