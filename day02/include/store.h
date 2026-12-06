#ifndef STORE_H
#define STORE_H
#include "book.h"
#include <stddef.h>
typedef struct HashNode HashNode;
typedef struct BstNode BstNode;
typedef struct Edge Edge;
typedef struct Store { Book *head; size_t count; HashNode **buckets; size_t capacity; BstNode *root; Edge **graph; size_t graph_cap; int previous_borrow; } Store;
Store *store_create(void); void store_destroy(Store *s);
int store_add(Store *s,Book *b); int store_remove(Store *s,int id);
Book *store_find_id(Store *s,int id); Book *store_find_title(Store *s,const char *title);
int store_update(Store *s,int id,const char *title,const char *author,const char *intro);
int store_borrow(Store *s,int id); void store_print(const Store *s);
void store_range(Store *s,int lo,int hi); void store_recommend(Store *s,int id);
void store_top(Store *s,size_t k); int store_save(Store *s,const char *path); int store_load(Store *s,const char *path);
void store_replace(Store *dst,Store *src);
#endif
