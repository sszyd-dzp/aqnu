#include "store.h"
#include <stdio.h>
#include <stdlib.h>
int store_save(Store*s,const char*path){if(!s||!path)return -1;FILE*f=fopen(path,"w");if(!f)return -1;for(Book*b=s->head;b;b=b->next)if(fprintf(f,"%d\t%d\t%s\t%s\t%s\n",b->id,b->borrow_count,b->title,b->author,b->intro)<0){fclose(f);return -1;}return fclose(f)==0?0:-1;}
int store_load(Store*s,const char*path){if(!s||!path)return -1;FILE*f=fopen(path,"r");if(!f)return -1;Store*tmp=store_create();if(!tmp){fclose(f);return -1;}char line[2048];int ok=1;while(fgets(line,sizeof line,f)){int id,bc;char title[64],author[32],intro[1800];if(sscanf(line,"%d\t%d\t%63[^\t]\t%31[^\t]\t%1799[^\n]",&id,&bc,title,author,intro)!=5||id<0||bc<0){ok=0;break;}Book*b=book_create(id,title,author,intro);if(!b||store_add(tmp,b)!=0){book_destroy(b);ok=0;break;}b->borrow_count=bc;}if(ferror(f))ok=0;fclose(f);if(!ok){store_destroy(tmp);return -1;}store_replace(s,tmp);return 0;}
