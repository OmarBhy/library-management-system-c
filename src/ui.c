#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/ui.h"
#include "../include/db.h"
#include "../include/books.h"
#include "../include/users.h"
#include "../include/borrow.h"

// ANSI Color Codes
#define COLOR_RESET   "\033[0m"
#define COLOR_RED     "\033[31m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_BG_BLUE "\033[44m"

// Clear input buffer
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Read a single character without waiting for Enter
static void wait_for_key(void) {
    printf("\n%s%sPress any key to continue...%s", COLOR_BOLD, COLOR_YELLOW, COLOR_RESET);
    getchar();
}

// Clear screen (works on Windows and Unix)
void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Pause screen and wait for user input
void pause_screen(void) {
    printf("\n%s%sPress Enter to continue...%s", COLOR_BOLD, COLOR_YELLOW, COLOR_RESET);
    getchar();
}

// Print a header with title
void print_header(const char *title) {
    int title_len = strlen(title);
    int total_width = 50;
    int padding = (total_width - title_len - 2) / 2;
    
    printf("\n%s", COLOR_CYAN);
    for (int i = 0; i < total_width + 2; i++) printf("=");
    printf("%s\n", COLOR_RESET);
    
    printf("%s|", COLOR_CYAN);
    for (int i = 0; i < padding; i++) printf(" ");
    printf("%s%s%s%s", COLOR_RESET, COLOR_BOLD, COLOR_GREEN, title);
    for (int i = 0; i < total_width - padding - title_len; i++) printf(" ");
    printf("%s|%s\n", COLOR_CYAN, COLOR_RESET);
    
    printf("%s", COLOR_CYAN);
    for (int i = 0; i < total_width + 2; i++) printf("=");
    printf("%s\n", COLOR_RESET);
}

// Print a separator line
void print_separator(void) {
    printf("%s", COLOR_CYAN);
    for (int i = 0; i < 50; i++) printf("-");
    printf("%s\n", COLOR_RESET);
}

// Get integer input with validation
int get_int_input(const char *prompt, int *value) {
    printf("%s%s%s", COLOR_YELLOW, prompt, COLOR_RESET);
    if (scanf("%d", value) != 1) {
        clear_input_buffer();
        printf("%s[ERROR] Invalid number. Please try again.%s\n", COLOR_RED, COLOR_RESET);
        return -1;
    }
    clear_input_buffer();
    return 0;
}

// Get string input with validation
int get_string_input(const char *prompt, char *buffer, size_t size) {
    printf("%s%s%s", COLOR_YELLOW, prompt, COLOR_RESET);
    if (fgets(buffer, size, stdin) == NULL) {
        printf("%s[ERROR] Failed to read input.%s\n", COLOR_RED, COLOR_RESET);
        return -1;
    }
    buffer[strcspn(buffer, "\n")] = 0;  // Remove newline
    return 0;
}

// ==================== MAIN MENU ====================

void ui_start(void) {
    clear_screen();
    print_header("Library Management System");
    printf("   Connecting to Database...\n");
    print_separator();
    
    if (db_connect() != 0) {
        printf("\n%s[ERROR] Failed to connect to database.%s\n", COLOR_RED, COLOR_RESET);
        printf("Please check your connection settings.\n");
        pause_screen();
        return;
    }
    
    printf("\n%s[OK] Database connection successful!%s\n", COLOR_GREEN, COLOR_RESET);
    pause_screen();
    
    ui_main_menu();
    
    db_disconnect();
}

void ui_main_menu(void) {
    int choice;
    
    while (1) {
        clear_screen();
        print_header("Main Menu");
        printf("\n");
        printf("  %s[1]%s Manage Books\n", COLOR_BLUE, COLOR_RESET);
        printf("  %s[2]%s Manage Users\n", COLOR_MAGENTA, COLOR_RESET);
        printf("  %s[3]%s Borrow Management\n", COLOR_CYAN, COLOR_RESET);
        printf("  %s[4]%s Statistics & Reports\n", COLOR_GREEN, COLOR_RESET);
        printf("  %s[0]%s Exit\n", COLOR_RED, COLOR_RESET);
        printf("\n");
        print_separator();
        
        if (get_int_input("Choose an option: ", &choice) != 0) {
            continue;
        }
        
        switch (choice) {
            case 1:
                ui_books_menu();
                break;
            case 2:
                ui_users_menu();
                break;
            case 3:
                ui_borrow_menu();
                break;
            case 4:
                ui_statistics_menu();
                break;
            case 0:
                clear_screen();
                print_header("Thank You!");
                printf("\n%sGoodbye! Have a great day.%s\n\n", COLOR_GREEN, COLOR_RESET);
                return;
            default:
                printf("Error: Invalid option. Please choose 0-4.\n");
                pause_screen();
        }
    }
}

// ==================== BOOKS MENU ====================

void ui_books_menu(void) {
    int choice;
    
    while (1) {
        clear_screen();
        print_header("Books Management");
        printf("\n");
        printf("  %s[1]%s Add Book\n", COLOR_GREEN, COLOR_RESET);
        printf("  %s[2]%s List All Books\n", COLOR_BLUE, COLOR_RESET);
        printf("  %s[3]%s Search Books\n", COLOR_YELLOW, COLOR_RESET);
        printf("  %s[4]%s Update Book\n", COLOR_CYAN, COLOR_RESET);
        printf("  %s[5]%s Delete Book\n", COLOR_RED, COLOR_RESET);
        printf("  %s[0]%s Back to Main Menu\n", COLOR_MAGENTA, COLOR_RESET);
        printf("\n");
        print_separator();
        
        if (get_int_input("Choose an option: ", &choice) != 0) {
            continue;
        }
        
        switch (choice) {
            case 1:
                ui_add_book();
                break;
            case 2:
                ui_list_books();
                break;
            case 3:
                ui_search_books();
                break;
            case 4:
                ui_update_book();
                break;
            case 5:
                ui_delete_book();
                break;
            case 0:
                return;
            default:
                printf("Error: Invalid option. Please choose 0-5.\n");
                pause_screen();
        }
    }
}

void ui_add_book(void) {
    clear_screen();
    print_header("Add New Book");
    
    char title[256], author[128], genre[64];
    int year, quantity;
    
    if (get_string_input("Enter book title: ", title, sizeof(title)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(title) == 0) {
        printf("%s[ERROR] Title cannot be empty.%s\n", COLOR_RED, COLOR_RESET);
        pause_screen();
        return;
    }
    
    if (get_string_input("Enter author name: ", author, sizeof(author)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(author) == 0) {
        printf("Error: Author cannot be empty.\n");
        pause_screen();
        return;
    }
    
    if (get_int_input("Enter publication year: ", &year) != 0) {
        pause_screen();
        return;
    }
    
    if (year < 1000 || year > 2100) {
        printf("Error: Invalid year. Please enter a year between 1000-2100.\n");
        pause_screen();
        return;
    }
    
    if (get_string_input("Enter genre: ", genre, sizeof(genre)) != 0) {
        pause_screen();
        return;
    }
    
    if (get_int_input("Enter quantity: ", &quantity) != 0) {
        pause_screen();
        return;
    }
    
    if (quantity < 1) {
        printf("Error: Quantity must be at least 1.\n");
        pause_screen();
        return;
    }
    
    printf("\n");
    print_separator();
    int result = books_add(title, author, year, genre, quantity);
    
    if (result > 0) {
        printf("\n%s[SUCCESS] Book added successfully!%s\n", COLOR_GREEN, COLOR_RESET);
    } else {
        printf("\n%s[ERROR] Failed to add book.%s\n", COLOR_RED, COLOR_RESET);
    }
    
    pause_screen();
}

void ui_list_books(void) {
    clear_screen();
    print_header("All Books");
    
    books_list();
    pause_screen();
}

void ui_search_books(void) {
    clear_screen();
    print_header("Search Books");
    
    char search_term[256];
    
    if (get_string_input("Enter book title to search: ", search_term, sizeof(search_term)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(search_term) == 0) {
        printf("Error: Search term cannot be empty.\n");
        pause_screen();
        return;
    }
    
    int results = books_search_by_title(search_term);
    
    if (results == 0) {
        printf("\nNo books found matching '%s'.\n", search_term);
    }
    
    pause_screen();
}

void ui_update_book(void) {
    clear_screen();
    print_header("Update Book");
    
    // Show all books first
    books_list();
    printf("\n");
    
    char search_title[256];
    if (get_string_input("Enter book title to search: ", search_title, sizeof(search_title)) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    int results = books_search_by_title(search_title);
    
    if (results == 0) {
        printf("\nNo books found. Please try again.\n");
        pause_screen();
        return;
    }
    
    int book_id;
    if (get_int_input("\nEnter book ID to update: ", &book_id) != 0) {
        pause_screen();
        return;
    }
    
    // Get current book data
    Book current_book;
    if (books_search_by_id(book_id, &current_book) != 0) {
        printf("\nError: Book with ID %d not found.\n", book_id);
        pause_screen();
        return;
    }
    
    // Display current values and get updates
    printf("\n");
    print_separator();
    printf("Current Book Information\n");
    print_separator();
    printf("Title:    %s\n", current_book.title);
    printf("Author:   %s\n", current_book.author);
    printf("Year:     %d\n", current_book.year);
    printf("Genre:    %s\n", current_book.genre);
    printf("Quantity: %d\n", current_book.quantity);
    print_separator();
    printf("\nEnter new values (press Enter to keep current value)\n\n");
    
    char input[256];
    char title[256], author[128], genre[64];
    int year, quantity;
    
    // Title
    printf("New title [%s]: ", current_book.title);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        if (strlen(input) > 0) {
            strncpy(title, input, sizeof(title) - 1);
        } else {
            strncpy(title, current_book.title, sizeof(title) - 1);
        }
    }
    
    // Author
    printf("New author [%s]: ", current_book.author);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        if (strlen(input) > 0) {
            strncpy(author, input, sizeof(author) - 1);
        } else {
            strncpy(author, current_book.author, sizeof(author) - 1);
        }
    }
    
    // Year
    printf("New year [%d]: ", current_book.year);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        if (strlen(input) > 0) {
            year = atoi(input);
            if (year < 1000 || year > 2100) {
                printf("Warning: Invalid year, keeping current value.\n");
                year = current_book.year;
            }
        } else {
            year = current_book.year;
        }
    }
    
    // Genre
    printf("New genre [%s]: ", current_book.genre);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        if (strlen(input) > 0) {
            strncpy(genre, input, sizeof(genre) - 1);
        } else {
            strncpy(genre, current_book.genre, sizeof(genre) - 1);
        }
    }
    
    // Quantity
    printf("New quantity [%d]: ", current_book.quantity);
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = 0;
        if (strlen(input) > 0) {
            quantity = atoi(input);
            if (quantity < 0) {
                printf("Warning: Invalid quantity, keeping current value.\n");
                quantity = current_book.quantity;
            }
        } else {
            quantity = current_book.quantity;
        }
    }
    
    printf("\n");
    print_separator();
    int result = books_update(book_id, title, author, year, genre, quantity);
    
    if (result == 0) {
        printf("\nSuccess: Book updated successfully!\n");
    } else {
        printf("\nError: Failed to update book.\n");
    }
    
    pause_screen();
}

void ui_delete_book(void) {
    clear_screen();
    print_header("Delete Book / Remove Copies");
    
    // Show all books first
    books_list();
    printf("\n");
    
    char search_title[256];
    if (get_string_input("Enter book title to search: ", search_title, sizeof(search_title)) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    int results = books_search_by_title(search_title);
    
    if (results == 0) {
        printf("\nNo books found. Please try again.\n");
        pause_screen();
        return;
    }
    
    int book_id;
    if (get_int_input("\nEnter book ID: ", &book_id) != 0) {
        pause_screen();
        return;
    }
    
    // Get book details
    Book delete_book;
    if (books_search_by_id(book_id, &delete_book) != 0) {
        printf("\n%s[ERROR] Book with ID %d not found.%s\n", COLOR_RED, book_id, COLOR_RESET);
        pause_screen();
        return;
    }
    
    printf("\n");
    print_separator();
    printf("%sBook Information:%s\n", COLOR_BOLD, COLOR_RESET);
    printf("  Title:    '%s'\n", delete_book.title);
    printf("  Author:   %s\n", delete_book.author);
    printf("  Quantity: %s%d copies%s\n", COLOR_YELLOW, delete_book.quantity, COLOR_RESET);
    print_separator();
    
    // Ask delete option
    printf("\n%sDelete Options:%s\n", COLOR_BOLD, COLOR_RESET);
    printf("  %s[1]%s Delete ALL copies (remove book completely)\n", COLOR_RED, COLOR_RESET);
    printf("  %s[2]%s Remove specific number of copies\n", COLOR_YELLOW, COLOR_RESET);
    printf("  %s[0]%s Cancel\n", COLOR_GREEN, COLOR_RESET);
    
    int delete_option;
    if (get_int_input("\nChoose option: ", &delete_option) != 0) {
        pause_screen();
        return;
    }
    
    if (delete_option == 0) {
        printf("\n%s[INFO] Operation cancelled.%s\n", COLOR_CYAN, COLOR_RESET);
        pause_screen();
        return;
    }
    
    if (delete_option == 1) {
        // Delete entire book
        int confirm;
        printf("\n%s[WARNING] This will permanently delete the book and ALL %d copies!%s\n", 
               COLOR_RED, delete_book.quantity, COLOR_RESET);
        if (get_int_input("Are you sure? (1=Yes, 0=No): ", &confirm) != 0) {
            pause_screen();
            return;
        }
        
        if (confirm != 1) {
            printf("\n%s[INFO] Deletion cancelled.%s\n", COLOR_CYAN, COLOR_RESET);
            pause_screen();
            return;
        }
        
        int result = books_delete(book_id);
        
        if (result == 0) {
            printf("\n%s[SUCCESS] Book deleted successfully!%s\n", COLOR_GREEN, COLOR_RESET);
        } else {
            printf("\n%s[ERROR] Failed to delete book.%s\n", COLOR_RED, COLOR_RESET);
        }
    }
    else if (delete_option == 2) {
        // Remove specific number of copies
        int copies_to_remove;
        printf("\nCurrent quantity: %d copies\n", delete_book.quantity);
        if (get_int_input("How many copies to remove? ", &copies_to_remove) != 0) {
            pause_screen();
            return;
        }
        
        if (copies_to_remove <= 0) {
            printf("\n%s[ERROR] Invalid number. Must be greater than 0.%s\n", COLOR_RED, COLOR_RESET);
            pause_screen();
            return;
        }
        
        if (copies_to_remove > delete_book.quantity) {
            printf("\n%s[ERROR] Cannot remove %d copies. Only %d copies available.%s\n", 
                   COLOR_RED, copies_to_remove, delete_book.quantity, COLOR_RESET);
            pause_screen();
            return;
        }
        
        int new_quantity = delete_book.quantity - copies_to_remove;
        
        printf("\n%s[INFO] Current: %d copies -> After removal: %d copies%s\n", 
               COLOR_YELLOW, delete_book.quantity, new_quantity, COLOR_RESET);
        
        int confirm;
        if (get_int_input("Confirm removal? (1=Yes, 0=No): ", &confirm) != 0) {
            pause_screen();
            return;
        }
        
        if (confirm != 1) {
            printf("\n%s[INFO] Operation cancelled.%s\n", COLOR_CYAN, COLOR_RESET);
            pause_screen();
            return;
        }
        
        // Update the book with new quantity
        int result = books_update(book_id, delete_book.title, delete_book.author, 
                                  delete_book.year, delete_book.genre, new_quantity);
        
        if (result == 0) {
            printf("\n%s[SUCCESS] Removed %d copies. New quantity: %d%s\n", 
                   COLOR_GREEN, copies_to_remove, new_quantity, COLOR_RESET);
        } else {
            printf("\n%s[ERROR] Failed to update book quantity.%s\n", COLOR_RED, COLOR_RESET);
        }
    }
    else {
        printf("\n%s[ERROR] Invalid option.%s\n", COLOR_RED, COLOR_RESET);
    }
    
    pause_screen();
}

// ==================== USERS MENU ====================

void ui_users_menu(void) {
    int choice;
    
    while (1) {
        clear_screen();
        print_header("Users Management");
        printf("\n");
        printf("  %s[1]%s Add User\n", COLOR_GREEN, COLOR_RESET);
        printf("  %s[2]%s List All Users\n", COLOR_BLUE, COLOR_RESET);
        printf("  %s[3]%s Search Users\n", COLOR_YELLOW, COLOR_RESET);
        printf("  %s[0]%s Back to Main Menu\n", COLOR_MAGENTA, COLOR_RESET);
        printf("\n");
        print_separator();
        
        if (get_int_input("Choose an option: ", &choice) != 0) {
            continue;
        }
        
        switch (choice) {
            case 1:
                ui_add_user();
                break;
            case 2:
                ui_list_users();
                break;
            case 3:
                ui_search_users();
                break;
            case 0:
                return;
            default:
                printf("Error: Invalid option. Please choose 0-3.\n");
                pause_screen();
        }
    }
}

void ui_add_user(void) {
    clear_screen();
    print_header("Add New User");
    
    char first_name[128], last_name[128], email[256];
    
    if (get_string_input("Enter first name: ", first_name, sizeof(first_name)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(first_name) == 0) {
        printf("Error: First name cannot be empty.\n");
        pause_screen();
        return;
    }
    
    if (get_string_input("Enter last name: ", last_name, sizeof(last_name)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(last_name) == 0) {
        printf("Error: Last name cannot be empty.\n");
        pause_screen();
        return;
    }
    
    if (get_string_input("Enter email: ", email, sizeof(email)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(email) == 0) {
        printf("Error: Email cannot be empty.\n");
        pause_screen();
        return;
    }
    
    printf("\n");
    print_separator();
    int result = users_add(first_name, last_name, email);
    
    if (result > 0) {
        printf("\nSuccess: User added successfully!\n");
    } else {
        printf("\nError: Failed to add user.\n");
    }
    
    pause_screen();
}

void ui_list_users(void) {
    clear_screen();
    print_header("All Users");
    
    users_list();
    pause_screen();
}

void ui_search_users(void) {
    clear_screen();
    print_header("Search Users");
    
    char search_term[256];
    
    if (get_string_input("Enter name or email to search: ", search_term, sizeof(search_term)) != 0) {
        pause_screen();
        return;
    }
    
    if (strlen(search_term) == 0) {
        printf("Error: Search term cannot be empty.\n");
        pause_screen();
        return;
    }
    
    int results = users_search_by_email(search_term);
    
    if (results == 0) {
        printf("\nNo users found matching '%s'.\n", search_term);
    }
    
    pause_screen();
}

// ==================== BORROW MENU ====================

void ui_borrow_menu(void) {
    int choice;
    
    while (1) {
        clear_screen();
        print_header("Borrow Management");
        printf("\n");
        printf("  %s[1]%s Borrow a Book\n", COLOR_GREEN, COLOR_RESET);
        printf("  %s[2]%s Return a Book\n", COLOR_BLUE, COLOR_RESET);
        printf("  %s[3]%s List Active Borrows\n", COLOR_YELLOW, COLOR_RESET);
        printf("  %s[4]%s List All Borrows\n", COLOR_CYAN, COLOR_RESET);
        printf("  %s[5]%s List Borrows by User\n", COLOR_MAGENTA, COLOR_RESET);
        printf("  %s[0]%s Back to Main Menu\n", COLOR_RED, COLOR_RESET);
        printf("\n");
        print_separator();
        
        if (get_int_input("Choose an option: ", &choice) != 0) {
            continue;
        }
        
        switch (choice) {
            case 1:
                ui_borrow_book();
                break;
            case 2:
                ui_return_book();
                break;
            case 3:
                ui_list_active_borrows();
                break;
            case 4:
                ui_list_all_borrows();
                break;
            case 5:
                ui_list_borrows_by_user();
                break;
            case 0:
                return;
            default:
                printf("Error: Invalid option. Please choose 0-5.\n");
                pause_screen();
        }
    }
}

void ui_borrow_book(void) {
    clear_screen();
    print_header("Borrow a Book");
    
    // Search for user
    char search_name[256];
    if (get_string_input("Enter user's name or email: ", search_name, sizeof(search_name)) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    int user_results = users_search_by_email(search_name);
    
    if (user_results == 0) {
        printf("\nNo users found. Please try again.\n");
        pause_screen();
        return;
    }
    
    int user_id;
    if (get_int_input("\nEnter user ID from the list above: ", &user_id) != 0) {
        pause_screen();
        return;
    }
    
    // Search for book
    char search_title[256];
    printf("\n");
    if (get_string_input("Enter book title: ", search_title, sizeof(search_title)) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    int book_results = books_search_by_title(search_title);
    
    if (book_results == 0) {
        printf("\nNo books found. Please try again.\n");
        pause_screen();
        return;
    }
    
    int book_id;
    if (get_int_input("\nEnter book ID from the list above: ", &book_id) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    print_separator();
    int result = borrow_book(user_id, book_id);
    
    if (result > 0) {
        printf("\nSuccess: Book borrowed successfully!\n");
    } else {
        printf("\nError: Failed to borrow book.\n");
    }
    
    pause_screen();
}

void ui_return_book(void) {
    clear_screen();
    print_header("Return a Book");
    
    // Show active borrows first
    borrow_list_active();
    
    int borrow_id;
    if (get_int_input("\nEnter borrow ID (or 0 to cancel): ", &borrow_id) != 0) {
        pause_screen();
        return;
    }
    
    if (borrow_id == 0) {
        printf("\nReturn cancelled.\n");
        pause_screen();
        return;
    }
    
    printf("\n");
    print_separator();
    int result = return_book(borrow_id);
    
    if (result == 0) {
        printf("\nSuccess: Book returned successfully!\n");
    } else {
        printf("\nError: Failed to return book.\n");
    }
    
    pause_screen();
}

void ui_list_active_borrows(void) {
    clear_screen();
    print_header("Active Borrows");
    
    borrow_list_active();
    pause_screen();
}

void ui_list_all_borrows(void) {
    clear_screen();
    print_header("All Borrow Records");
    
    borrow_list_all();
    pause_screen();
}

void ui_list_borrows_by_user(void) {
    clear_screen();
    print_header("List Borrows by User");
    
    // Search for user
    char search_name[256];
    if (get_string_input("Enter user's name or email: ", search_name, sizeof(search_name)) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    int user_results = users_search_by_email(search_name);
    
    if (user_results == 0) {
        printf("\nNo users found. Please try again.\n");
        pause_screen();
        return;
    }
    
    int user_id;
    if (get_int_input("\nEnter user ID from the list above: ", &user_id) != 0) {
        pause_screen();
        return;
    }
    
    printf("\n");
    borrow_list_by_user(user_id);
    pause_screen();
}

// ==================== STATISTICS MENU ====================

void ui_statistics_menu(void) {
    int choice;
    
    while (1) {
        clear_screen();
        print_header("Statistics & Reports");
        printf("\n");
        printf("  %s[1]%s Library Overview\n", COLOR_GREEN, COLOR_RESET);
        printf("  %s[2]%s Books by Genre\n", COLOR_BLUE, COLOR_RESET);
        printf("  %s[3]%s Most Popular Books\n", COLOR_MAGENTA, COLOR_RESET);
        printf("  %s[4]%s Most Active Borrowers\n", COLOR_CYAN, COLOR_RESET);
        printf("  %s[5]%s Borrow Statistics\n", COLOR_YELLOW, COLOR_RESET);
        printf("  %s[0]%s Back to Main Menu\n", COLOR_RED, COLOR_RESET);
        printf("\n");
        print_separator();
        
        if (get_int_input("Choose an option: ", &choice) != 0) {
            continue;
        }
        
        switch (choice) {
            case 1:
                ui_library_overview();
                break;
            case 2:
                ui_books_by_genre();
                break;
            case 3:
                ui_most_popular_books();
                break;
            case 4:
                ui_most_active_borrowers();
                break;
            case 5:
                ui_borrow_statistics();
                break;
            case 0:
                return;
            default:
                printf("Error: Invalid option. Please choose 0-5.\n");
                pause_screen();
        }
    }
}

void ui_library_overview(void) {
    clear_screen();
    print_header("Library Overview");
    
    printf("\n%s=== TOTAL BOOKS IN LIBRARY ===%s", COLOR_BOLD, COLOR_RESET);
    books_total_quantity();
    
    printf("\n%s=== BORROW STATISTICS ===%s", COLOR_BOLD, COLOR_RESET);
    borrow_stats_overview();
    
    pause_screen();
}

void ui_books_by_genre(void) {
    clear_screen();
    print_header("Books by Genre");
    
    printf("\n%sGenre distribution in the library:%s\n", COLOR_BOLD, COLOR_RESET);
    books_stats_by_genre();
    
    pause_screen();
}

void ui_most_popular_books(void) {
    clear_screen();
    print_header("Most Popular Books");
    
    printf("\n%sTop 10 most borrowed books:%s\n", COLOR_BOLD, COLOR_RESET);
    books_most_popular();
    
    pause_screen();
}

void ui_most_active_borrowers(void) {
    clear_screen();
    print_header("Most Active Borrowers");
    
    printf("\n%sTop 10 users with most borrows:%s\n", COLOR_BOLD, COLOR_RESET);
    borrow_most_active_user();
    
    pause_screen();
}

void ui_borrow_statistics(void) {
    clear_screen();
    print_header("Borrow Statistics");
    
    printf("\n%sOverall borrow statistics:%s\n", COLOR_BOLD, COLOR_RESET);
    borrow_stats_overview();
    
    printf("\n%sTop active borrowers:%s\n", COLOR_BOLD, COLOR_RESET);
    borrow_most_active_user();
    
    pause_screen();
}
