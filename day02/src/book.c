#include "book.h"
#include <stdlib.h>
#include <string.h>
static int copy(char *d,size_t n,const char *s){ if(!s||!s[0]||strlen(s)>=n)return 0; memcpy(d,s,strlen(s)+1); return 1; }
Book *book_create(int id,const char *title,const char *author,const char *intro){ if(id<0||!title||!author||!intro||!title[0]||!author[0]||strlen(title)>=64||strlen(author)>=32)return NULL; Book *b=calloc(1,sizeof *b); if(!b)return NULL; if(!copy(b->title,sizeof b->title,title)||!copy(b->author,sizeof b->author,author)){free(b);return NULL;} b->intro=malloc(strlen(intro)+1); if(!b->intro){free(b);return NULL;} strcpy(b->intro,intro); b->id=id; return b; }
void book_destroy(Book *b){if(b){free(b->intro);free(b);}}
