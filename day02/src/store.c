#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INITIAL_CAP 16
struct HashNode{char *key;Book *book;struct HashNode *next;};
struct BstNode{int id;Book *book;struct BstNode *l,*r;};
struct Edge{int to;struct Edge *next;};
static unsigned hash(const char*s){unsigned h=5381;while(*s)h=h*33u+(unsigned char)*s++;return h;}
static BstNode *bst_add(BstNode*n,Book*b){if(!n){n=calloc(1,sizeof*n);if(n){n->id=b->id;n->book=b;}return n;}if(b->id<n->id)n->l=bst_add(n->l,b);else if(b->id>n->id)n->r=bst_add(n->r,b);return n;}
static Book *bst_find(BstNode*n,int id){while(n){if(id==n->id)return n->book;n=id<n->id?n->l:n->r;}return NULL;}
static BstNode *bst_min(BstNode*n){while(n&&n->l)n=n->l;return n;}
static BstNode *bst_del(BstNode*n,int id){if(!n)return NULL;if(id<n->id)n->l=bst_del(n->l,id);else if(id>n->id)n->r=bst_del(n->r,id);else{if(!n->l){BstNode*r=n->r;free(n);return r;}if(!n->r){BstNode*l=n->l;free(n);return l;}BstNode*m=bst_min(n->r);n->id=m->id;n->book=m->book;n->r=bst_del(n->r,m->id);}return n;}
static void bst_free(BstNode*n){if(n){bst_free(n->l);bst_free(n->r);free(n);}}
static void range_walk(BstNode*n,int lo,int hi){if(!n)return;if(n->id>lo)range_walk(n->l,lo,hi);if(n->id>=lo&&n->id<=hi)printf("%d %s (%s)\n",n->id,n->book->title,n->book->author);if(n->id<hi)range_walk(n->r,lo,hi);}
static void hash_put(Store*s,Book*b){size_t i=hash(b->title)%s->capacity;HashNode*n=malloc(sizeof*n);if(!n)return;n->key=b->title;n->book=b;n->next=s->buckets[i];s->buckets[i]=n;}
static void hash_del(Store*s,const char*t){size_t i=hash(t)%s->capacity;HashNode**p=&s->buckets[i];while(*p){if(strcmp((*p)->key,t)==0){HashNode*x=*p;*p=x->next;free(x);return;}p=&(*p)->next;}}
static void graph_edge(Store*s,int a,int b){if(a<0||b<0||(size_t)a>=s->graph_cap||(size_t)b>=s->graph_cap)return;Edge*x=malloc(sizeof*x),*y=malloc(sizeof*y);if(!x||!y){free(x);free(y);return;}x->to=b;x->next=s->graph[a];s->graph[a]=x;y->to=a;y->next=s->graph[b];s->graph[b]=y;}
Store *store_create(void){Store*s=calloc(1,sizeof*s);if(!s)return NULL;s->capacity=INITIAL_CAP;s->buckets=calloc(s->capacity,sizeof* s->buckets);s->graph_cap=4096;s->graph=calloc(s->graph_cap,sizeof* s->graph);if(!s->buckets||!s->graph){store_destroy(s);return NULL;}s->previous_borrow=-1;return s;}
static void store_clear(Store*s){if(!s)return;Book*b=s->head;while(b){Book*n=b->next;book_destroy(b);b=n;}if(s->buckets){for(size_t i=0;i<s->capacity;i++){HashNode*n=s->buckets[i];while(n){HashNode*x=n->next;free(n);n=x;}}free(s->buckets);}bst_free(s->root);if(s->graph){for(size_t i=0;i<s->graph_cap;i++){Edge*e=s->graph[i];while(e){Edge*x=e->next;free(e);e=x;}}free(s->graph);}}
void store_destroy(Store*s){if(s){store_clear(s);free(s);}}
void store_replace(Store*dst,Store*src){if(!dst||!src||dst==src)return;store_clear(dst);*dst=*src;free(src);}
Book *store_find_id(Store*s,int id){return s?bst_find(s->root,id):NULL;}
Book *store_find_title(Store*s,const char*t){if(!s||!t)return NULL;size_t i=hash(t)%s->capacity;for(HashNode*n=s->buckets[i];n;n=n->next)if(strcmp(n->key,t)==0)return n->book;return NULL;}
int store_add(Store*s,Book*b){if(!s||!b)return -3;if(store_find_id(s,b->id))return -1;if(store_find_title(s,b->title))return -2;BstNode*old=s->root;s->root=bst_add(s->root,b);if(!s->root)return -4;if(s->root==old&&old&&bst_find(old,b->id)!=b)return -4;hash_put(s,b);b->next=s->head;s->head=b;s->count++;return 0;}
int store_remove(Store*s,int id){if(!s)return -1;Book**p=&s->head;while(*p&&(*p)->id!=id)p=&(*p)->next;if(!*p)return -1;Book*b=*p;*p=b->next;hash_del(s,b->title);s->root=bst_del(s->root,id);s->count--;book_destroy(b);return 0;}
int store_update(Store*s,int id,const char*t,const char*a,const char*i){Book*b=store_find_id(s,id);if(!b||!t||!a||!i||!t[0]||!a[0]||strlen(t)>=64||strlen(a)>=32)return -1;Book*other=store_find_title(s,t);if(other&&other!=b)return -2;char*intro=malloc(strlen(i)+1);if(!intro)return -3;strcpy(intro,i);hash_del(s,b->title);strcpy(b->title,t);strcpy(b->author,a);free(b->intro);b->intro=intro;hash_put(s,b);return 0;}
int store_borrow(Store*s,int id){Book*b=store_find_id(s,id);if(!b)return -1;b->borrow_count++;if(s->previous_borrow>=0&&s->previous_borrow!=id)graph_edge(s,s->previous_borrow,id);s->previous_borrow=id;return 0;}
void store_print(const Store*s){if(!s||!s->count){puts("暂无图书");return;}for(Book*b=s->head;b;b=b->next)printf("ID:%d | %s | %s | 借阅:%d | %s\n",b->id,b->title,b->author,b->borrow_count,b->intro);}
void store_range(Store*s,int lo,int hi){if(!s||lo>hi){puts("范围参数无效");return;}range_walk(s->root,lo,hi);}
void store_recommend(Store*s,int id){if(!s||id<0||(size_t)id>=s->graph_cap){puts("ID超出推荐索引范围");return;}int*seen=calloc(s->graph_cap,sizeof(int)),*q=malloc(s->graph_cap*sizeof(int));if(!seen||!q){free(seen);free(q);puts("内存不足");return;}size_t h=0,t=0;q[t++]=id;seen[id]=1;puts("相关图书推荐：");while(h<t){int u=q[h++];for(Edge*e=s->graph[u];e;e=e->next)if(!seen[e->to]){seen[e->to]=1;q[t++]=e->to;if(e->to!=id){Book*b=store_find_id(s,e->to);if(b)printf("%d %s\n",b->id,b->title);}}}free(seen);free(q);}
typedef struct{Book*b;} Item;
static int worse(Book*a,Book*b){return a->borrow_count<b->borrow_count||(a->borrow_count==b->borrow_count&&a->id>b->id);}
void store_top(Store*s,size_t k){if(!s||!k)return;if(k>s->count)k=s->count;Book**h=malloc(k*sizeof* h);if(!h)return;size_t n=0;for(Book*b=s->head;b;b=b->next){if(n<k){size_t x=n++;h[x]=b;while(x){size_t p=(x-1)/2;if(!worse(h[x],h[p]))break;Book*z=h[x];h[x]=h[p];h[p]=z;x=p;}}else if(worse(h[0],b)){h[0]=b;size_t x=0;for(;;){size_t l=x*2+1,r=l+1,m=x;if(l<n&&worse(h[l],h[m]))m=l;if(r<n&&worse(h[r],h[m]))m=r;if(m==x)break;Book*z=h[x];h[x]=h[m];h[m]=z;x=m;}}}puts("热门图书 Top-K：");for(size_t j=0;j<n;j++)for(size_t x=j+1;x<n;x++)if(worse(h[j],h[x])){Book*z=h[j];h[j]=h[x];h[x]=z;}for(size_t j=0;j<n;j++)printf("%d %s 借阅%d\n",h[j]->id,h[j]->title,h[j]->borrow_count);free(h);}
