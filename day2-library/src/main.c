#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void line(char*b,size_t n,const char*prompt){printf("%s",prompt);if(!fgets(b,(int)n,stdin)){b[0]=0;return;}size_t z=strlen(b);if(z&&b[z-1]=='\n')b[z-1]=0;else{int c;while((c=getchar())!='\n'&&c!=EOF){}}}
static int number(const char*p,int*out){char b[64],*e;line(b,sizeof b,p);long v=strtol(b,&e,10);if(e==b||*e||v<0||v>2147483647L)return 0;*out=(int)v;return 1;}
int main(void){Store*s=store_create();if(!s){puts("初始化失败");return 1;} (void)store_load(s,"library.dat");char op[16];for(;;){puts("\n====== 图书管理系统 ======\n1 添加  2 按ID查询  3 按书名查询  4 全部图书\n5 修改  6 删除  7 借阅  8 ID范围查询\n9 相关推荐  10 热门Top-K  11 保存  0 退出");line(op,sizeof op,"请选择：");int id,rc;if(!strcmp(op,"0"))break;
if(!strcmp(op,"1")){char t[128],a[64],i[1024];if(!number("ID：",&id)){puts("ID无效");continue;}line(t,sizeof t,"书名：");line(a,sizeof a,"作者：");line(i,sizeof i,"简介：");Book*b=book_create(id,t,a,i);if(!b){puts("信息无效或内存不足");continue;}rc=store_add(s,b);if(rc){book_destroy(b);printf("添加失败，错误码 %d（-1重复ID，-2重复书名）\n",rc);}else puts("添加成功");}
else if(!strcmp(op,"2")){if(!number("ID：",&id))continue;Book*b=store_find_id(s,id);if(b)printf("%d | %s | %s | 借阅%d | %s\n",b->id,b->title,b->author,b->borrow_count,b->intro);else puts("未找到");}
else if(!strcmp(op,"3")){char t[128];line(t,sizeof t,"书名：");Book*b=store_find_title(s,t);if(b)printf("%d | %s | %s\n",b->id,b->title,b->author);else puts("未找到");}
else if(!strcmp(op,"4"))store_print(s);
else if(!strcmp(op,"5")){char t[128],a[64],i[1024];if(!number("要修改的ID：",&id))continue;line(t,sizeof t,"新书名：");line(a,sizeof a,"新作者：");line(i,sizeof i,"新简介：");rc=store_update(s,id,t,a,i);puts(rc?"修改失败":"修改成功");}
else if(!strcmp(op,"6")){if(!number("要删除的ID：",&id))continue;puts(store_remove(s,id)?"删除失败":"删除成功");}
else if(!strcmp(op,"7")){if(!number("借阅图书ID：",&id))continue;puts(store_borrow(s,id)?"借阅失败":"借阅成功，次数已增加");}
else if(!strcmp(op,"8")){int lo,hi;if(!number("起始ID：",&lo)||!number("结束ID：",&hi))continue;store_range(s,lo,hi);}
else if(!strcmp(op,"9")){if(!number("根据哪本书推荐（ID）：",&id))continue;store_recommend(s,id);}
else if(!strcmp(op,"10")){int k;if(!number("Top-K 数量：",&k)||k==0)continue;store_top(s,(size_t)k);}
else if(!strcmp(op,"11"))puts(store_save(s,"library.dat")?"保存失败":"保存成功");else puts("无效选项");}
if(store_save(s,"library.dat")){ puts("退出时保存失败"); }
store_destroy(s);
puts("系统已退出");
return 0;
}
