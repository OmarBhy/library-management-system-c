#ifndef USERS_H
#define USERS_H

// User structure
typedef struct {
    int id;
    char first_name[128];
    char last_name[128];
    char email[256];
} User;

// User management functions
int users_add(const char *first_name, const char *last_name, const char *email);
int users_list(void);
int users_search_by_id(int user_id, User *user);
int users_search_by_email(const char *email);  // Returns number of results found

#endif // USERS_H
