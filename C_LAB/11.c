#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SIZE 53
typedef struct Employee { int id; char name[60],designation[60],dept[60]; struct Employee *nextId,*nextDept; } Employee;
Employee *idIndex[SIZE],*deptIndex[SIZE];
unsigned hi(int x){return (unsigned)x%SIZE;}
unsigned hs(const char*s){unsigned h=5381;while(*s)h=((h<<5)+h)+(unsigned char)*s++;return h%SIZE;}
void line(char*s,size_t n){if(fgets(s,(int)n,stdin))s[strcspn(s,"\n")]=0;}
Employee*findId(int id){for(Employee*p=idIndex[hi(id)];p;p=p->nextId)if(p->id==id)return p;return NULL;}
void add(void){
    int id;char name[60],des[60],dept[60];printf("Employee number: ");if(scanf("%d",&id)!=1)return;while(getchar()!='\n');
    if(findId(id)){puts("Employee number already exists.");return;}
    printf("Name: ");line(name,sizeof name);printf("Designation: ");line(des,sizeof des);printf("Department: ");line(dept,sizeof dept);
    Employee*p=calloc(1,sizeof*p);if(!p){perror("calloc");return;}p->id=id;snprintf(p->name,sizeof p->name,"%s",name);snprintf(p->designation,sizeof p->designation,"%s",des);snprintf(p->dept,sizeof p->dept,"%s",dept);
    p->nextId=idIndex[hi(id)];idIndex[hi(id)]=p;p->nextDept=deptIndex[hs(dept)];deptIndex[hs(dept)]=p;puts("Employee added.");
}
void search(void){int id;printf("Employee number: ");if(scanf("%d",&id)!=1)return;Employee*p=findId(id);if(p)printf("%d | %s | %s | %s\n",p->id,p->name,p->designation,p->dept);else puts("Employee not found.");}
void removeEmp(void){
    int id;printf("Employee number to remove: ");if(scanf("%d",&id)!=1)return;Employee*p=findId(id);if(!p){puts("Employee not found.");return;}
    Employee**a=&idIndex[hi(id)];while(*a&&*a!=p)a=&(*a)->nextId;if(*a)*a=p->nextId;
    Employee**b=&deptIndex[hs(p->dept)];while(*b&&*b!=p)b=&(*b)->nextDept;if(*b)*b=p->nextDept;free(p);puts("Employee removed.");
}
void byDept(void){char d[60];printf("Department: ");while(getchar()!='\n');line(d,sizeof d);int found=0;for(Employee*p=deptIndex[hs(d)];p;p=p->nextDept)if(!strcmp(p->dept,d)){printf("%d | %s | %s\n",p->id,p->name,p->designation);found=1;}if(!found)puts("No employees in that department.");}
void cleanup(void){for(int i=0;i<SIZE;++i){Employee*p=idIndex[i];while(p){Employee*n=p->nextId;free(p);p=n;}idIndex[i]=NULL;deptIndex[i]=NULL;}}
int main(void){int ch;do{puts("\n1.Add employee 2.Search by employee number 3.Remove employee 4.Display by department 5.Exit");printf("Choice: ");if(scanf("%d",&ch)!=1)break;switch(ch){case 1:while(getchar()!='\n');add();break;case 2:search();break;case 3:removeEmp();break;case 4:byDept();break;case 5:break;default:puts("Invalid choice.");}}while(ch!=5);cleanup();return 0;}

