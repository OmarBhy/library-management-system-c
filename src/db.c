#include <stdio.h>
#include <stdlib.h>
#include <libpq-fe.h>
#include "../include/db.h"

// Global database connection
PGconn *conn = NULL;

/**
 * Connect to the Neon PostgreSQL database
 * Returns 0 on success, -1 on failure
 */
int db_connect(void) {
    const char *conninfo = "postgresql://neondb_owner:npg_TXglB5VRWPI6@ep-lucky-truth-agnrmtlw-pooler.c-2.eu-central-1.aws.neon.tech/neondb?sslmode=require&channel_binding=require";
    
    // Make a connection to the database
    conn = PQconnectdb(conninfo);
    
    // Check to see that the backend connection was successfully made
    if (PQstatus(conn) != CONNECTION_OK) {
        fprintf(stderr, "Connection to database failed: %s", PQerrorMessage(conn));
        PQfinish(conn);
        conn = NULL;
        return -1;
    }
    
    printf("Successfully connected to Neon PostgreSQL database.\n");
    return 0;
}

/**
 * Disconnect from the database
 */
void db_disconnect(void) {
    if (conn != NULL) {
        PQfinish(conn);
        conn = NULL;
        printf("Database connection closed.\n");
    }
}

/**
 * Check if database connection is active
 * Returns 1 if connected, 0 otherwise
 */
int db_check_connection(void) {
    if (conn == NULL) {
        return 0;
    }
    
    if (PQstatus(conn) != CONNECTION_OK) {
        return 0;
    }
    
    return 1;
}

/**
 * Ensure database connection is active, reconnect if needed
 * Returns 0 on success (connected), -1 on failure
 */
int db_ensure_connection(void) {
    // Check if connection exists and is valid
    if (conn != NULL && PQstatus(conn) == CONNECTION_OK) {
        // Ping the database to verify connection is alive
        PGresult *res = PQexec(conn, "SELECT 1");
        if (PQresultStatus(res) == PGRES_TUPLES_OK) {
            PQclear(res);
            return 0; // Connection is good
        }
        PQclear(res);
    }
    
    // Connection is dead or doesn't exist, try to reconnect
    if (conn != NULL) {
        PQfinish(conn);
        conn = NULL;
    }
    
    fprintf(stderr, "\nConnection lost. Reconnecting...\n");
    int result = db_connect();
    
    if (result == 0) {
        fprintf(stderr, "Reconnected successfully.\n");
    }
    
    return result;
}

/**
 * Drop the available column from books table
 * Returns 0 on success, -1 on failure
 */
int db_drop_available_column(void) {
    if (db_ensure_connection() != 0) {
        fprintf(stderr, "Database not connected.\n");
        return -1;
    }
    
    PGresult *res = PQexec(conn, "ALTER TABLE books DROP COLUMN IF EXISTS available");
    
    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        fprintf(stderr, "Failed to drop available column: %s", PQerrorMessage(conn));
        PQclear(res);
        return -1;
    }
    
    PQclear(res);
    printf("Successfully dropped 'available' column from books table.\n");
    return 0;
}
