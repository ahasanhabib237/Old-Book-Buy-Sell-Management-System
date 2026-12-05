#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#define MAX_USERS 100
#define MAX_BOOKS 500
#define MAX_NAME 50
#define MAX_PASS 30
#define MAX_TITLE 100
#define MAX_AUTHOR 60
#define USERS_FILE "users.txt"
#define BOOKS_FILE "books.txt"
/* -------------------- Structures -------------------- */
typedef struct {
int id;
char username[MAX_NAME];
char password[MAX_PASS];
char role; /* 'B' or 'S' */
double total_sold;
double total_spent;
} User;
typedef struct {
int id;
char title[MAX_TITLE];
char author[MAX_AUTHOR];
int year;
double price;
int qty;
int seller_id;
} Book;
/* -------------------- Global variables -------------------- */
User users[MAX_USERS];
int user_count = 0;
int next_user_id = 1;
Book books[MAX_BOOKS];
int book_count = 0;
int next_book_id = 1;
int current_user_index = -1;
/* -------------------- Helper Functions -------------------- */
void trim_newline(char *s) {
int n = strlen(s);
if (n > 0 && s[n-1] == '\n')
s[n-1] = '\0';
}
void to_lower_str(const char *src, char *dst) {
int i = 0;
while (src[i]) {
dst[i] = tolower((unsigned char)src[i]);
i++;
}
dst[i] = '\0';
}
void pause_screen() {
printf("\nPress Enter to continue...");
getchar();
}
int user_index_by_id(int uid) {
for (int i = 0; i < user_count; i++)
if (users[i].id == uid) return i;
return -1;
}
int find_book_index_by_id(int id) {
for (int i = 0; i < book_count; i++)
if (books[i].id == id) return i;
return -1;
}
/* -------------------- File Handling -------------------- */
void save_users() {
FILE *f = fopen(USERS_FILE, "w");
if (!f) return;
for (int i = 0; i < user_count; i++) {
fprintf(f, "%d|%s|%s|%c|%.2f|%.2f\n",
users[i].id,
users[i].username,
users[i].password,
users[i].role,
users[i].total_sold,
users[i].total_spent);
}
fclose(f);
}
void load_users() {
FILE *f = fopen(USERS_FILE, "r");
if (!f) return;
char line[256];
user_count = 0;
next_user_id = 1;
while (fgets(line, sizeof(line), f)) {
trim_newline(line);
if (strlen(line) == 0) continue;
char *p = strtok(line, "|");
users[user_count].id = atoi(p);
p = strtok(NULL, "|");
strncpy(users[user_count].username, p, MAX_NAME);
p = strtok(NULL, "|");
strncpy(users[user_count].password, p, MAX_PASS);
p = strtok(NULL, "|");
users[user_count].role = p[0];
p = strtok(NULL, "|");
users[user_count].total_sold = atof(p);
p = strtok(NULL, "|");
users[user_count].total_spent = atof(p);
if (users[user_count].id >= next_user_id)
next_user_id = users[user_count].id + 1;
user_count++;
}
fclose(f);
}
void save_books() {
FILE *f = fopen(BOOKS_FILE, "w");
if (!f) return;
for (int i = 0; i < book_count; i++) {
fprintf(f, "%d|%s|%s|%d|%.2f|%d|%d\n",
books[i].id,
books[i].title,
books[i].author,
books[i].year,
books[i].price,
books[i].qty,
books[i].seller_id);
}
fclose(f);
}
void load_books() {
FILE *f = fopen(BOOKS_FILE, "r");
if (!f) return;
char line[512];
book_count = 0;
next_book_id = 1;
while (fgets(line, sizeof(line), f)) {
trim_newline(line);
if (strlen(line) == 0) continue;
char *p = strtok(line, "|");
books[book_count].id = atoi(p);
p = strtok(NULL, "|");
strncpy(books[book_count].title, p, MAX_TITLE);
p = strtok(NULL, "|");
strncpy(books[book_count].author, p, MAX_AUTHOR);
p = strtok(NULL, "|");
books[book_count].year = atoi(p);
p = strtok(NULL, "|");
books[book_count].price = atof(p);
p = strtok(NULL, "|");
books[book_count].qty = atoi(p);
p = strtok(NULL, "|");
books[book_count].seller_id = atoi(p);
if (books[book_count].id >= next_book_id)
next_book_id = books[book_count].id + 1;
book_count++;
}
fclose(f);
}
/* -------------------- User Account Functions -------------------- */
int username_exists(const char *name) {
for (int i = 0; i < user_count; i++)
if (strcmp(users[i].username, name) == 0) return 1;
return 0;
}
void register_user() {
char name[MAX_NAME], pass[MAX_PASS], role_buf[5];
printf("Register as (B = buyer, S = seller): ");
fgets(role_buf, sizeof(role_buf), stdin);
trim_newline(role_buf);
char role = toupper(role_buf[0]);
if (role != 'B' && role != 'S') {
printf("Invalid role.\n");
return;
}
printf("Username: ");
fgets(name, sizeof(name), stdin);
trim_newline(name);
if (username_exists(name)) {
printf("Username already exists.\n");
return;
}
printf("Password: ");
fgets(pass, sizeof(pass), stdin);
trim_newline(pass);
users[user_count].id = next_user_id++;
strcpy(users[user_count].username, name);
strcpy(users[user_count].password, pass);
users[user_count].role = role;
users[user_count].total_sold = 0;
users[user_count].total_spent = 0;
user_count++;
save_users();
/* NEW MESSAGE HERE */
printf("Registration successful. Assalamualikum.\n");
}
void login_user() {
if (current_user_index != -1) {
printf("Already logged in.\n");
return;
}
char name[MAX_NAME], pass[MAX_PASS];
printf("Username: ");
fgets(name, sizeof(name), stdin);
trim_newline(name);
printf("Password: ");
fgets(pass, sizeof(pass), stdin);
trim_newline(pass);
for (int i = 0; i < user_count; i++) {
if (strcmp(users[i].username, name) == 0 &&
strcmp(users[i].password, pass) == 0) {
current_user_index = i;
printf("Login successful. Assalamualikum.\n");
return;
}
}
printf("Login failed.\n");
}
void logout_user() {
if (current_user_index == -1) {
printf("Not logged in.\n");
return;
}
current_user_index = -1;
/* NEW MESSAGE HERE */
printf("Allah Hafez\n");
}
/* -------------------- Seller Functions -------------------- */
void seller_add_book() {
char buf[256];
Book b;
b.id = next_book_id++;
printf("Title: ");
fgets(b.title, sizeof(b.title), stdin);
trim_newline(b.title);
printf("Author: ");
fgets(b.author, sizeof(b.author), stdin);
trim_newline(b.author);
printf("Year: ");
fgets(buf, sizeof(buf), stdin);
b.year = atoi(buf);
printf("Price: ");
fgets(buf, sizeof(buf), stdin);
b.price = atof(buf);
printf("Quantity: ");
fgets(buf, sizeof(buf), stdin);
b.qty = atoi(buf);
b.seller_id = users[current_user_index].id;
books[book_count++] = b;
save_books();
printf("Book added with ID %d\n", b.id);
}
void seller_list_my_books() {
int sid = users[current_user_index].id;
int found = 0;
printf("\nList of my books:\n");
printf("ID Title Author Year Price Qty\n");
for (int i = 0; i < book_count; i++) {
if (books[i].seller_id == sid) {
printf("%-4d %-34s %-22s %-5d %-6.2f %d\n",
books[i].id, books[i].title, books[i].author,
books[i].year, books[i].price, books[i].qty);
found = 1;
}
}
if (!found) printf("No books found.\n");
}
void seller_delete_book() {
char buf[16];
printf("Enter Book ID: ");
fgets(buf, sizeof(buf), stdin);
int id = atoi(buf);
int idx = find_book_index_by_id(id);
if (idx == -1) {
printf("Book not found.\n");
return;
}
if (books[idx].seller_id != users[current_user_index].id) {
printf("Permission denied.\n");
return;
}
for (int i = idx; i < book_count - 1; i++)
books[i] = books[i+1];
book_count--;
save_books();
printf("Book deleted.\n");
}
void seller_show_total_sales() {
printf("Total sales: %.2f\n",
users[current_user_index].total_sold);
}
/* -------------------- Buyer Functions -------------------- */
void list_all_books() {
printf("\nList of all books:\n");
printf("ID Title Author Year Price Qty\n");
for (int i = 0; i < book_count; i++) {
printf("%-4d %-34s %-22s %-5d %-6.2f %d\n",
books[i].id, books[i].title, books[i].author,
books[i].year, books[i].price, books[i].qty);
}
}
void buyer_search_books() {
char term[100];
printf("Search term: ");
fgets(term, sizeof(term), stdin);
trim_newline(term);
char term_l[100];
to_lower_str(term, term_l);
printf("\nSearch Results:\n");
printf("ID Title Author Year Price Qty\n");
for (int i = 0; i < book_count; i++) {
char tl[MAX_TITLE], al[MAX_AUTHOR];
to_lower_str(books[i].title, tl);
to_lower_str(books[i].author, al);
if (strstr(tl, term_l) || strstr(al, term_l)) {
printf("%-4d %-34s %-22s %-5d %-6.2f %d\n",
books[i].id, books[i].title, books[i].author,
books[i].year, books[i].price, books[i].qty);
}
}
}
void buyer_buy_book() {
char buf[32];
printf("Enter Book ID: ");
fgets(buf, sizeof(buf), stdin);
int id = atoi(buf);
int idx = find_book_index_by_id(id);
if (idx == -1) {
printf("Book not found.\n");
return;
}
printf("Quantity: ");
fgets(buf, sizeof(buf), stdin);
int qty = atoi(buf);
if (qty <= 0 || qty > books[idx].qty) {
printf("Invalid quantity.\n");
return;
}
double total = qty * books[idx].price;
books[idx].qty -= qty;
users[current_user_index].total_spent += total;
int seller_idx = user_index_by_id(books[idx].seller_id);
if (seller_idx != -1)
users[seller_idx].total_sold += total;
save_books();
save_users();
printf("Purchase successful. Total = %.2f\n", total);
}
void buyer_show_total_spent() {
printf("Total spent: %.2f\n",
users[current_user_index].total_spent);
}
/* -------------------- Menus -------------------- */
void guest_menu() {
char choice[8];
while (1) {
printf("\n=== Guest Menu ===\n");
printf("1. Register\n");
printf("2. Login\n");
printf("3. List of all books\n");
printf("0. Exit\n");
printf("Choose: ");
fgets(choice, sizeof(choice), stdin);
switch (atoi(choice)) {
case 1: register_user(); pause_screen(); break;
case 2: login_user(); pause_screen();
if (current_user_index != -1) return;
break;
case 3: list_all_books(); pause_screen(); break;
case 0:
printf("Allah Hafez\n");
save_users();
save_books();
exit(0);
default: printf("Invalid.\n");
}
}
}
void seller_menu() {
char choice[8];
while (current_user_index != -1 &&
users[current_user_index].role == 'S') {
printf("\n=== Seller Menu ===\n");
printf("1. Add book\n");
printf("2. Delete my book\n");
printf("3. List of my books\n");
printf("4. List of all books\n");
printf("5. Total sales\n");
printf("6. Logout\n");
printf("Choose: ");
fgets(choice, sizeof(choice), stdin);
switch (atoi(choice)) {
case 1: seller_add_book(); pause_screen(); break;
case 2: seller_delete_book(); pause_screen(); break;
case 3: seller_list_my_books(); pause_screen(); break;
case 4: list_all_books(); pause_screen(); break;
case 5: seller_show_total_sales(); pause_screen(); break;
case 6: logout_user(); return;
default: printf("Invalid.\n");
}
}
}
void buyer_menu() {
char choice[8];
while (current_user_index != -1 &&
users[current_user_index].role == 'B') {
printf("\n=== Buyer Menu ===\n");
printf("1. Search books\n");
printf("2. Buy book\n");
printf("3. List of all books\n");
printf("4. Total spent\n");
printf("5. Logout\n");
printf("Choose: ");
fgets(choice, sizeof(choice), stdin);
switch (atoi(choice)) {
case 1: buyer_search_books(); pause_screen(); break;
case 2: buyer_buy_book(); pause_screen(); break;
case 3: list_all_books(); pause_screen(); break;
case 4: buyer_show_total_spent(); pause_screen(); break;
case 5: logout_user(); return;
default: printf("Invalid.\n");
}
}
}
/* -------------------- Main -------------------- */
int main() {
load_users();
load_books();
while (1) {
if (current_user_index == -1)
guest_menu();
else if (users[current_user_index].role == 'S')
seller_menu();
else
buyer_menu();
}
return 0;
}