#ifndef DB_H
#define DB_H

#include <libpq-fe.h>

// Global database connection
extern PGconn *conn;

// Database connection functions
int db_connect(void);
void db_disconnect(void);
int db_check_connection(void);
int db_ensure_connection(void);
int db_drop_available_column(void);

#endif // DB_H
