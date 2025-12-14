/* Library Management System - Fixed and Professional Implementation */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ============= STRUCTURE DEFINITIONS ============= */
typedef struct {
    int bookID;
    char title[100];
    char author[100];
    char genre[50];
    int quantity;
    float price;
    int issuedCopies;
} Book;

typedef struct {
    int memberID;
    char name[100];
    char email[100];
    char phone[15];
    int booksIssued;
    int maxBooksAllowed;
} Member;

typedef struct {
    int transactionID;
    int bookID;
    int memberID;
    time_t issueDate;
    time_t dueDate;
    time_t returnDate;
    int isReturned;
} Transaction;

/* ============= GLOBAL VARIABLES ============= */
Book *books = NULL;
Member *members = NULL;
Transaction *transactions = NULL;
int bookCount = 0, memberCount = 0, transactionCount = 0;
int bookCapacity = 0, memberCapacity = 0, transactionCapacity = 0;

const char *BOOKS_FILE = "books.dat";
const char *MEMBERS_FILE = "members.dat";
const char *TRANSACTIONS_FILE = "transactions.dat";
const int INITIAL_CAPACITY = 50;
const int CAPACITY_INCREMENT = 25;

/* ============= UTILITY FUNCTIONS ============= */

int caseInsensitiveCompare(const char *str1, const char *str2) {
    if (!str1 || !str2) return -1;
    while (*str1 && *str2) {
        if (tolower((unsigned char)*str1) != tolower((unsigned char)*str2)) {
            return tolower((unsigned char)*str1) - tolower((unsigned char)*str2);
        }
        str1++;
        str2++;
    }
    return tolower((unsigned char)*str1) - tolower((unsigned char)*str2);
}

void *safeRealloc(void *ptr, size_t size) {
    void *newPtr = realloc(ptr, size);
    if (!newPtr) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(ptr);
        exit(EXIT_FAILURE);
    }
    return newPtr;
}

int expandBooks() {
    if (bookCount >= bookCapacity) {
        bookCapacity += CAPACITY_INCREMENT;
        books = safeRealloc(books, sizeof(Book) * bookCapacity);
        return 1;
    }
    return 0;
}

int expandMembers() {
    if (memberCount >= memberCapacity) {
        memberCapacity += CAPACITY_INCREMENT;
        members = safeRealloc(members, sizeof(Member) * memberCapacity);
        return 1;
    }
    return 0;
}

int expandTransactions() {
    if (transactionCount >= transactionCapacity) {
        transactionCapacity += CAPACITY_INCREMENT;
        transactions = safeRealloc(transactions, sizeof(Transaction) * transactionCapacity);
        return 1;
    }
    return 0;
}

int compareBooks(const void *a, const void *b) {
    return ((Book *)a)->bookID - ((Book *)b)->bookID;
}

void sortBooks() {
    qsort(books, bookCount, sizeof(Book), compareBooks);
}

int getValidatedInteger(const char *prompt, int minValue, int maxValue) {
    int value;
    int valid = 0;
    while (!valid) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter an integer.\n");
            continue;
        }
        if (value < minValue || value > maxValue) {
            printf("Value must be between %d and %d.\n", minValue, maxValue);
            continue;
        }
        valid = 1;
    }
    return value;
}

/* ============= FILE HANDLING MODULES ============= */

void saveBooks() {
    FILE *file = fopen(BOOKS_FILE, "wb");
    if (!file) {
        fprintf(stderr, "Error opening books file for writing!\n");
        return;
    }
    if (fwrite(&bookCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error writing book count!\n");
    }
    if (bookCount > 0 && fwrite(books, sizeof(Book), bookCount, file) != (size_t)bookCount) {
        fprintf(stderr, "Error writing book data!\n");
    }
    fclose(file);
    printf("Books saved successfully.\n");
}

void loadBooks() {
    FILE *file = fopen(BOOKS_FILE, "rb");
    if (!file) {
        printf("No existing book database. Starting fresh.\n");
        bookCount = 0;
        bookCapacity = INITIAL_CAPACITY;
        books = malloc(sizeof(Book) * bookCapacity);
        if (!books) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }
        return;
    }
    if (fread(&bookCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error reading book count!\n");
        fclose(file);
        return;
    }
    bookCapacity = bookCount + CAPACITY_INCREMENT;
    books = malloc(sizeof(Book) * bookCapacity);
    if (!books) {
        fprintf(stderr, "Memory allocation failed!\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    if (bookCount > 0 && fread(books, sizeof(Book), bookCount, file) != (size_t)bookCount) {
        fprintf(stderr, "Error reading book data!\n");
    }
    fclose(file);
    sortBooks();
    printf("Books loaded successfully. (Total: %d)\n", bookCount);
}

void saveMembers() {
    FILE *file = fopen(MEMBERS_FILE, "wb");
    if (!file) {
        fprintf(stderr, "Error opening members file for writing!\n");
        return;
    }
    if (fwrite(&memberCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error writing member count!\n");
    }
    if (memberCount > 0 && fwrite(members, sizeof(Member), memberCount, file) != (size_t)memberCount) {
        fprintf(stderr, "Error writing member data!\n");
    }
    fclose(file);
    printf("Members saved successfully.\n");
}

void loadMembers() {
    FILE *file = fopen(MEMBERS_FILE, "rb");
    if (!file) {
        printf("No existing member database. Starting fresh.\n");
        memberCount = 0;
        memberCapacity = INITIAL_CAPACITY;
        members = malloc(sizeof(Member) * memberCapacity);
        if (!members) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }
        return;
    }
    if (fread(&memberCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error reading member count!\n");
        fclose(file);
        return;
    }
    memberCapacity = memberCount + CAPACITY_INCREMENT;
    members = malloc(sizeof(Member) * memberCapacity);
    if (!members) {
        fprintf(stderr, "Memory allocation failed!\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    if (memberCount > 0 && fread(members, sizeof(Member), memberCount, file) != (size_t)memberCount) {
        fprintf(stderr, "Error reading member data!\n");
    }
    fclose(file);
    printf("Members loaded successfully. (Total: %d)\n", memberCount);
}

void saveTransactions() {
    FILE *file = fopen(TRANSACTIONS_FILE, "wb");
    if (!file) {
        fprintf(stderr, "Error opening transactions file for writing!\n");
        return;
    }
    if (fwrite(&transactionCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error writing transaction count!\n");
    }
    if (transactionCount > 0 && fwrite(transactions, sizeof(Transaction), transactionCount, file) != (size_t)transactionCount) {
        fprintf(stderr, "Error writing transaction data!\n");
    }
    fclose(file);
}

void loadTransactions() {
    FILE *file = fopen(TRANSACTIONS_FILE, "rb");
    if (!file) {
        transactionCount = 0;
        transactionCapacity = INITIAL_CAPACITY * 2;
        transactions = malloc(sizeof(Transaction) * transactionCapacity);
        if (!transactions) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }
        return;
    }
    if (fread(&transactionCount, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error reading transaction count!\n");
        fclose(file);
        return;
    }
    transactionCapacity = transactionCount + CAPACITY_INCREMENT;
    transactions = malloc(sizeof(Transaction) * transactionCapacity);
    if (!transactions) {
        fprintf(stderr, "Memory allocation failed!\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    if (transactionCount > 0 && fread(transactions, sizeof(Transaction), transactionCount, file) != (size_t)transactionCount) {
        fprintf(stderr, "Error reading transaction data!\n");
    }
    fclose(file);
}

/* ============= SEARCH MODULES ============= */

int binarySearchBook(int bookID) {
    int left = 0, right = bookCount - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (books[mid].bookID == bookID) {
            return mid;
        }
        if (books[mid].bookID < bookID) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int searchMemberByID(int memberID) {
    for (int i = 0; i < memberCount; i++) {
        if (members[i].memberID == memberID) {
            return i;
        }
    }
    return -1;
}

int searchBookByTitle(const char *title) {
    for (int i = 0; i < bookCount; i++) {
        if (caseInsensitiveCompare(books[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

/* ============= BOOK MANAGEMENT ============= */

void addBook() {
    Book newBook;
    printf("\n--- Add New Book ---\n");
    
    newBook.bookID = getValidatedInteger("Enter Book ID (positive): ", 1, 1000000);
    
    if (binarySearchBook(newBook.bookID) != -1) {
        printf("Book with this ID already exists!\n");
        return;
    }
    
    getchar();
    printf("Enter Title: ");
    if (!fgets(newBook.title, sizeof(newBook.title), stdin)) {
        printf("Error reading title.\n");
        return;
    }
    newBook.title[strcspn(newBook.title, "\n")] = 0;
    if (strlen(newBook.title) == 0) {
        printf("Title cannot be empty.\n");
        return;
    }
    
    printf("Enter Author: ");
    if (!fgets(newBook.author, sizeof(newBook.author), stdin)) {
        printf("Error reading author.\n");
        return;
    }
    newBook.author[strcspn(newBook.author, "\n")] = 0;
    if (strlen(newBook.author) == 0) {
        printf("Author cannot be empty.\n");
        return;
    }
    
    printf("Enter Genre: ");
    if (!fgets(newBook.genre, sizeof(newBook.genre), stdin)) {
        printf("Error reading genre.\n");
        return;
    }
    newBook.genre[strcspn(newBook.genre, "\n")] = 0;
    
    newBook.quantity = getValidatedInteger("Enter Quantity: ", 1, 10000);
    newBook.price = 0;
    printf("Enter Price: ");
    if (scanf("%f", &newBook.price) != 1 || newBook.price < 0) {
        printf("Invalid price.\n");
        return;
    }
    
    newBook.issuedCopies = 0;
    
    expandBooks();
    books[bookCount++] = newBook;
    sortBooks();
    saveBooks();
    printf("Book added successfully!\n");
}

void viewAllBooks() {
    if (bookCount == 0) {
        printf("No books in the library.\n");
        return;
    }
    printf("\n--- All Books ---\n");
    printf("%-6s %-30s %-20s %-15s %-5s %-8s %-8s\n", 
        "ID", "Title", "Author", "Genre", "Qty", "Price", "Issued");
    printf("===================================================================================\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%-6d %-30s %-20s %-15s %-5d $%-7.2f %-8d\n", 
            books[i].bookID, books[i].title, books[i].author, 
            books[i].genre, books[i].quantity, books[i].price, books[i].issuedCopies);
    }
}

void searchBook() {
    printf("\n1. Search by ID\n2. Search by Title\nChoose: ");
    int choice = getValidatedInteger("", 1, 2);
    
    if (choice == 1) {
        int id = getValidatedInteger("Enter Book ID: ", 1, 1000000);
        int idx = binarySearchBook(id);
        if (idx != -1) {
            printf("\nBook Found:\n");
            printf("ID: %d, Title: %s, Author: %s, Genre: %s, Available: %d, Price: $%.2f\n",
                books[idx].bookID, books[idx].title, books[idx].author, 
                books[idx].genre, books[idx].quantity - books[idx].issuedCopies, books[idx].price);
        } else {
            printf("Book not found!\n");
        }
    } else {
        getchar();
        char title[100];
        printf("Enter Title: ");
        if (!fgets(title, sizeof(title), stdin)) {
            printf("Error reading title.\n");
            return;
        }
        title[strcspn(title, "\n")] = 0;
        int idx = searchBookByTitle(title);
        if (idx != -1) {
            printf("\nBook Found:\n");
            printf("ID: %d, Title: %s, Author: %s, Genre: %s, Available: %d, Price: $%.2f\n",
                books[idx].bookID, books[idx].title, books[idx].author, 
                books[idx].genre, books[idx].quantity - books[idx].issuedCopies, books[idx].price);
        } else {
            printf("Book not found!\n");
        }
    }
}

/* ============= MEMBER MANAGEMENT ============= */

void addMember() {
    Member newMember;
    printf("\n--- Add New Member ---\n");
    
    newMember.memberID = getValidatedInteger("Enter Member ID (positive): ", 1, 1000000);
    
    if (searchMemberByID(newMember.memberID) != -1) {
        printf("Member with this ID already exists!\n");
        return;
    }
    
    getchar();
    printf("Enter Name: ");
    if (!fgets(newMember.name, sizeof(newMember.name), stdin)) {
        printf("Error reading name.\n");
        return;
    }
    newMember.name[strcspn(newMember.name, "\n")] = 0;
    if (strlen(newMember.name) == 0) {
        printf("Name cannot be empty.\n");
        return;
    }
    
    printf("Enter Email: ");
    if (!fgets(newMember.email, sizeof(newMember.email), stdin)) {
        printf("Error reading email.\n");
        return;
    }
    newMember.email[strcspn(newMember.email, "\n")] = 0;
    
    printf("Enter Phone: ");
    if (!fgets(newMember.phone, sizeof(newMember.phone), stdin)) {
        printf("Error reading phone.\n");
        return;
    }
    newMember.phone[strcspn(newMember.phone, "\n")] = 0;
    
    newMember.booksIssued = 0;
    newMember.maxBooksAllowed = 5;
    
    expandMembers();
    members[memberCount++] = newMember;
    saveMembers();
    printf("Member added successfully!\n");
}

void viewAllMembers() {
    if (memberCount == 0) {
        printf("No members registered.\n");
        return;
    }
    printf("\n--- All Members ---\n");
    printf("%-6s %-20s %-25s %-12s %-6s\n", "ID", "Name", "Email", "Phone", "Books");
    printf("=======================================================================\n");
    for (int i = 0; i < memberCount; i++) {
        printf("%-6d %-20s %-25s %-12s %-6d\n", 
            members[i].memberID, members[i].name, members[i].email, 
            members[i].phone, members[i].booksIssued);
    }
}

/* ============= TRANSACTION MANAGEMENT ============= */

void issueBook() {
    printf("\n--- Issue Book ---\n");
    int bookID = getValidatedInteger("Enter Book ID: ", 1, 1000000);
    int memberID = getValidatedInteger("Enter Member ID: ", 1, 1000000);
    
    int bookIdx = binarySearchBook(bookID);
    int memberIdx = searchMemberByID(memberID);
    
    if (bookIdx == -1) {
        printf("Book not found!\n");
        return;
    }
    if (memberIdx == -1) {
        printf("Member not found!\n");
        return;
    }
    if (books[bookIdx].quantity - books[bookIdx].issuedCopies <= 0) {
        printf("Book not available!\n");
        return;
    }
    if (members[memberIdx].booksIssued >= members[memberIdx].maxBooksAllowed) {
        printf("Member has reached maximum book limit!\n");
        return;
    }
    
    Transaction newTrans;
    newTrans.transactionID = transactionCount + 1;
    newTrans.bookID = bookID;
    newTrans.memberID = memberID;
    newTrans.issueDate = time(NULL);
    newTrans.dueDate = newTrans.issueDate + (14 * 24 * 60 * 60);
    newTrans.returnDate = 0;
    newTrans.isReturned = 0;
    
    expandTransactions();
    transactions[transactionCount++] = newTrans;
    books[bookIdx].issuedCopies++;
    members[memberIdx].booksIssued++;
    
    saveTransactions();
    saveBooks();
    saveMembers();
    printf("Book issued successfully! Due date: %s", ctime(&newTrans.dueDate));
}

void returnBook() {
    printf("\n--- Return Book ---\n");
    int transID = getValidatedInteger("Enter Transaction ID: ", 1, transactionCount);
    
    int idx = transID - 1;
    if (transactions[idx].isReturned) {
        printf("Book already returned!\n");
        return;
    }
    
    transactions[idx].returnDate = time(NULL);
    transactions[idx].isReturned = 1;
    
    int bookIdx = binarySearchBook(transactions[idx].bookID);
    int memberIdx = searchMemberByID(transactions[idx].memberID);
    
    if (bookIdx != -1 && memberIdx != -1) {
        books[bookIdx].issuedCopies--;
        members[memberIdx].booksIssued--;
    }
    
    saveTransactions();
    saveBooks();
    saveMembers();
    printf("Book returned successfully!\n");
}

void viewTransactions() {
    if (transactionCount == 0) {
        printf("No transactions found.\n");
        return;
    }
    printf("\n--- All Transactions ---\n");
    for (int i = 0; i < transactionCount; i++) {
        printf("TransID: %d, BookID: %d, MemberID: %d, Status: %s\n",
            transactions[i].transactionID, transactions[i].bookID, 
            transactions[i].memberID, transactions[i].isReturned ? "Returned" : "Pending");
    }
}

/* ============= MAIN PROGRAM ============= */

void displayMenu() {
    printf("\n========== LIBRARY MANAGEMENT SYSTEM ==========\n");
    printf("1. Add Book\n");
    printf("2. View All Books\n");
    printf("3. Search Book\n");
    printf("4. Add Member\n");
    printf("5. View All Members\n");
    printf("6. Issue Book\n");
    printf("7. Return Book\n");
    printf("8. View Transactions\n");
    printf("9. Exit\n");
}

int main() {
    loadBooks();
    loadMembers();
    loadTransactions();
    
    int choice;
    while (1) {
        displayMenu();
        printf("Enter choice (1-9): ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number between 1 and 9.\n");
            continue;
        }
        
        switch (choice) {
            case 1: addBook(); break;
            case 2: viewAllBooks(); break;
            case 3: searchBook(); break;
            case 4: addMember(); break;
            case 5: viewAllMembers(); break;
            case 6: issueBook(); break;
            case 7: returnBook(); break;
            case 8: viewTransactions(); break;
            case 9:
                printf("Exiting... Goodbye!\n");
                free(books);
                free(members);
                free(transactions);
                return EXIT_SUCCESS;
            default:
                printf("Invalid choice! Please enter a number between 1 and 9.\n");
        }
    }
}
