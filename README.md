# Library Management System (Gestion d'une Bibliothèque)

A professional C-based library management system with a Text User Interface (TUI) that connects to a Neon PostgreSQL 18 cloud database. Features quantity-based inventory management, automatic reconnection handling, and a colorful ASCII interface optimized for Windows terminal.

## Project Structure

```
.
├── main.c              # Main entry point (launches TUI)
├── compile.ps1         # PowerShell build script (MSYS2/GCC)
├── Makefile            # Alternative build configuration
├── include/            # Header files
│   ├── db.h           # Database connection interface
│   ├── books.h        # Books management interface
│   ├── users.h        # Users management interface
│   ├── borrow.h       # Borrow management interface
│   └── ui.h           # Text User Interface declarations
├── src/               # Source files
│   ├── db.c           # Database connection with auto-reconnect
│   ├── books.c        # Books CRUD with quantity tracking
│   ├── users.c        # Users management implementation
│   ├── borrow.c       # Borrow/return with inventory updates
│   └── ui.c           # Complete TUI implementation (~819 lines)
└── build/             # Compiled executable (library_manager.exe)
```

## Database Schema

The application uses a quantity-based inventory system with the following PostgreSQL 18 schema:

### users
- `id` (SERIAL PRIMARY KEY)
- `first_name` (VARCHAR)
- `last_name` (VARCHAR)
- `email` (VARCHAR UNIQUE)

### books
- `id` (SERIAL PRIMARY KEY)
- `title` (VARCHAR)
- `author` (VARCHAR)
- `year` (INTEGER)
- `genre` (VARCHAR)
- `quantity` (INTEGER) - Number of copies available (replaces boolean "available" column)

### borrow
- `id` (SERIAL PRIMARY KEY)
- `user_id` (INTEGER, FOREIGN KEY → users.id)
- `book_id` (INTEGER, FOREIGN KEY → books.id)
- `borrow_date` (TIMESTAMP)
- `return_date` (TIMESTAMP, NULLABLE)

**Key Design Decisions:**
- **No "available" boolean** - A book is available when `quantity > 0`
- **Quantity tracking** - Supports multiple copies of the same book
- **Automatic updates** - Borrowing decrements quantity, returning increments it

## Prerequisites

### Windows (MSYS2 + PostgreSQL 18)
This project is designed for Windows using MSYS2 toolchain:

**1. MSYS2 (GCC 15.2.0):**
```powershell
# Download and install from: https://www.msys2.org/
# Add to PATH: C:\msys64\mingw64\bin
```

**2. PostgreSQL 18 Client Library (libpq):**
```bash
# In MSYS2 MINGW64 terminal:
pacman -S mingw-w64-x86_64-postgresql
```

**3. Verify Installation:**
```powershell
gcc --version          # Should show GCC 15.2.0
pg_config --version    # Should show PostgreSQL 18.x
```

### Required Libraries
- `libpq` - PostgreSQL client library
- `ws2_32` - Windows Sockets 2 (for SSL)
- `secur32` - Windows Security Support Provider (for SSL)

## Building the Project

### Using PowerShell Script (Recommended)
```powershell
.\compile.ps1
```
This automatically:
- Compiles all source files with MSYS2 GCC
- Links PostgreSQL and Windows SSL libraries
- Launches the program in a new terminal window

### Manual Compilation
```powershell
gcc main.c src\db.c src\books.c src\users.c src\borrow.c src\ui.c -Iinclude -lpq -lws2_32 -lsecur32 -o build\library_manager.exe
```

### Using Makefile (Alternative)
```bash
make          # Compile
make run      # Compile and run
make clean    # Remove build files
make rebuild  # Clean and rebuild
```

## Running the Application

```powershell
.\compile.ps1
# OR
.\build\library_manager.exe
```

The application launches with a colorful Text User Interface (TUI) featuring:
- **ANSI color coding**: Green for success, Red for errors, Yellow for warnings, Cyan for info
- **ASCII-based design**: Compatible with Windows cmd.exe terminal
- **Clear navigation**: Numbered menus with input validation
- **Automatic reconnection**: Handles SSL timeouts from Neon database

## Features

### Text User Interface (TUI)
- **Main Menu**: Books, Users, Borrow/Return operations, Statistics & Reports
- **Color-coded feedback**: Success (green), Errors (red), Warnings (yellow), Info (cyan)
- **Input validation**: Type checking, range validation, empty input handling
- **Search by name**: No need to memorize IDs - search books by title, users by email
- **Clean layout**: ASCII art headers, separators, formatted tables

### Books Management
- ✅ **Add books** - Title, author, year, genre, quantity (supports 1000+ copies)
- ✅ **List all books** - Displays ID, title, author, year, genre, quantity
- ✅ **Search by title** - Find books without knowing the ID
- ✅ **Update book info** - Modify title, author, year, genre, quantity
- ✅ **Delete books** - Two options:
  - Delete ALL copies (remove book completely)
  - Delete specific quantity (for damaged/missing copies)

### Users Management
- ✅ **Add users** - First name, last name, email
- ✅ **List all users** - Displays ID, full name, email
- ✅ **Search by email** - Find users by email address
- ✅ **Search by ID** - Direct lookup when ID is known

### Borrow Management
- ✅ **Borrow books** - Search by title, automatic quantity decrement
- ✅ **Return books** - Automatic quantity increment
- ✅ **Availability checking** - Cannot borrow when quantity = 0
- ✅ **List active borrows** - Shows unreturned books
- ✅ **List all borrow history** - Complete transaction log
- ✅ **List user borrows** - Filter by specific user

### Statistics & Reports 📊
- ✅ **Library Overview** - Total book titles, total copies, borrow statistics
- ✅ **Books by Genre** - Genre distribution with:
  - Number of different titles per genre
  - Total copies per genre
  - Sorted by popularity
- ✅ **Most Popular Books** - Top 10 most borrowed books with circulation data
- ✅ **Most Active Borrowers** - Top 10 users with:
  - Total lifetime borrows
  - Currently active borrows (unreturned)
- ✅ **Borrow Statistics** - Complete overview:
  - Total borrow transactions
  - Currently borrowed books (active)
  - Returned books count
- ✅ **Real-world analytics** - Genre popularity, inventory totals, user engagement metrics

### Database Features
- ✅ **Automatic reconnection** - Handles Neon SSL connection timeouts
- ✅ **Transaction safety** - COMMIT/ROLLBACK for borrow operations
- ✅ **Connection pooling** - Managed by Neon's pooler
- ✅ **Parameterized queries** - SQL injection protection
- ✅ **Aggregation queries** - COUNT, SUM, GROUP BY for statistics

## Database Connection

The application connects to a **Neon PostgreSQL 18** cloud database:

```c
// Connection string in src/db.c
postgresql://neondb_owner:npg_TXglB5VRWPI6@ep-lucky-truth-agnrmtlw-pooler.c-2.eu-central-1.aws.neon.tech/neondb?sslmode=require&channel_binding=require
```

### Connection Features:
- ✅ **SSL/TLS required** - Encrypted connections via `sslmode=require`
- ✅ **Channel binding** - Enhanced security with `channel_binding=require`
- ✅ **Connection pooling** - Managed by Neon's pooler (ep-lucky-truth-agnrmtlw-pooler)
- ✅ **Auto-reconnection** - `db_ensure_connection()` pings and reconnects if needed
- ✅ **Timeout handling** - Gracefully recovers from SSL timeouts

### Database Operations:
- All functions call `db_ensure_connection()` before executing queries
- Connection is verified with `SELECT 1` ping before operations
- Automatic reconnection on SSL closure or timeout
- Connection state tracked globally via `PGconn *conn`

## Security Considerations

⚠️ **Current Implementation:**
- Database credentials are hardcoded in `src/db.c`
- No user authentication system
- Direct database access from client

⚠️ **For Production Use:**
1. **Environment Variables:**
   ```c
   const char *conninfo = getenv("DATABASE_URL");
   if (!conninfo) {
       fprintf(stderr, "DATABASE_URL not set\n");
       return -1;
   }
   ```

2. **Configuration File:**
   ```ini
   [database]
   host=ep-lucky-truth-agnrmtlw-pooler.c-2.eu-central-1.aws.neon.tech
   port=5432
   user=neondb_owner
   password=***********
   dbname=neondb
   ```

3. **Security Enhancements:**
   - Implement user authentication (login/logout)
   - Add role-based access control (admin/librarian/user)
   - Use prepared statements (already implemented)
   - Add audit logging for all operations
   - Encrypt sensitive data at rest
   - Rate limiting for borrow operations

4. **Network Security:**
   - SSL/TLS already enabled
   - Consider VPN for production deployments
   - Whitelist IP addresses in Neon firewall

## Troubleshooting

### Connection Issues

**"SSL connection has been closed unexpectedly"**
- ✅ **Fixed** - Auto-reconnection implemented via `db_ensure_connection()`
- Database pings before each operation and reconnects if needed
- Connection timeout handling built-in

**Cannot connect to database**
- Verify Neon database is running: Check [Neon Console](https://console.neon.tech/)
- Check internet connectivity
- Ensure firewall allows outbound SSL connections (port 5432)
- Verify connection string in `src/db.c` is correct

### Compilation Errors

**"cannot open source file libpq-fe.h"**
```powershell
# Install PostgreSQL development library
pacman -S mingw-w64-x86_64-postgresql
```

**"Permission denied" when compiling**
- Close any running `library_manager.exe` processes
- Antivirus may be locking the executable
- Run PowerShell as Administrator

**GCC not found**
- Add MSYS2 to PATH: `C:\msys64\mingw64\bin`
- Verify: `gcc --version` (should show 15.2.0)

### Runtime Errors

**Unicode/Emoji characters display as gibberish**
- ✅ **Fixed** - All Unicode replaced with ASCII characters
- Uses `[OK]`, `[ERROR]`, `===` instead of ✓, ✗, ╔═╗
- ANSI color codes work on Windows cmd.exe

**Double Enter key presses required**
- ✅ **Fixed** - Removed redundant `clear_input_buffer()` calls
- Single Enter press now works correctly

**Books table missing "quantity" column**
```sql
-- Run this migration on your Neon database:
ALTER TABLE books ADD COLUMN quantity INT DEFAULT 1;
ALTER TABLE books DROP COLUMN IF EXISTS available;
```

**Wrong book quantity after borrow/return**
- Check borrow transactions: `SELECT * FROM borrow WHERE return_date IS NULL;`
- Verify quantity constraints in database
- Ensure no other applications are modifying the database

### Performance Issues

**Slow query execution**
- Neon pooler may be cold-starting (first query after idle period)
- Add indexes: `CREATE INDEX idx_books_title ON books(title);`
- Add indexes: `CREATE INDEX idx_users_email ON users(email);`

**Program hangs on startup**
- Network timeout to Neon (check internet connection)
- Database is unreachable (verify Neon project is active)
- SSL handshake failing (check Windows SSL certificates)

## Technical Details

### Architecture
- **Language**: C (ISO C standard)
- **Compiler**: GCC 15.2.0 (MSYS2 MinGW64)
- **Database**: PostgreSQL 18 (Neon Cloud)
- **UI**: Text User Interface (TUI) with ANSI colors
- **Platform**: Windows (optimized for cmd.exe)

### Code Statistics
- **Total Lines**: ~2500+ lines of C code
- **Main TUI**: `src/ui.c` (~1000 lines)
- **Modules**: Database, Books, Users, Borrow, UI
- **Functions**: 40+ functions across 5 modules

### Key Technologies
- **libpq**: PostgreSQL C client library
- **ANSI Escape Codes**: Terminal colors (ESC[31m, ESC[32m, etc.)
- **Windows Sockets**: ws2_32.lib for SSL support
- **Security Support**: secur32.lib for SSL handshake

### Design Patterns
- **Modular Design**: Separate files for each domain (books, users, borrow)
- **Global Connection**: Single `PGconn *conn` managed by db.c
- **Error Handling**: Return codes (0 = success, -1 = failure)
- **Input Validation**: Centralized in `get_int_input()` and `get_string_input()`
- **Auto-Reconnection**: Connection health check before each query

### Database Best Practices
- **Prepared Statements**: Using `PQexecParams()` for SQL injection prevention
- **Transactions**: BEGIN/COMMIT/ROLLBACK for atomic borrow operations
- **Connection Pooling**: Neon's managed pooler (ep-lucky-truth-agnrmtlw-pooler)
- **SSL/TLS**: Required for all connections

## Known Limitations

1. **Single User**: No multi-user authentication system
2. **No Backup**: No built-in database backup functionality
3. **Limited Search**: Title and email search only (no full-text search)
4. **No Date Filtering**: Statistics don't filter by date ranges
5. **Windows Only**: Optimized for Windows terminal (ANSI colors may not work on Linux/Mac without adjustments)

## Future Enhancements

- [ ] User authentication and sessions
- [ ] Late fee calculation for overdue books
- [ ] Email notifications for due dates
- [ ] Export reports (CSV, PDF)
- [ ] Full-text search across all fields
- [ ] Book reservation system
- [ ] Multi-language support
- [ ] Web-based admin panel
- [ ] Mobile app integration
- [ ] Barcode scanner support
- [ ] Date range filtering for statistics
- [ ] Graphical charts for reports (using external tools)
- [ ] Book cover images

## License

This project is created for educational purposes.

## Contributors

Developed as a Windows-native C application with PostgreSQL backend.

## Version History

- **v2.1** (Dec 2025) - Added Statistics & Reports menu with genre analytics, popular books, active borrowers
- **v2.0** (Dec 2025) - Added TUI, quantity-based inventory, auto-reconnection, ASCII UI
- **v1.5** - Quantity tracking, removed boolean "available" column
- **v1.0** - Initial release with basic CRUD operations
