#ifndef BOOK_H
#define BOOK_H
#include <stddef.h>
typedef struct Book { int id; char title[64]; char author[32]; char *intro; int borrow_count; struct Book *next; } Book;
Book *book_create(int id,const char *title,const char *author,const char *intro);
void book_destroy(Book *b);
#endif
