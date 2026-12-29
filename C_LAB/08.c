#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
typedef struct Student { char usn[24], name[60], dept[40]; int sem; struct Student *next; } Student;
Student *head = NULL;
void readLine(char *s, size_t n) { if (fgets(s,(int)n,stdin)) s[strcspn(s,"\n")]='\0'; }
Student *createNode(void) {
    Student *p=calloc(1,sizeof *p); if (!p) { perror("calloc"); exit(EXIT_FAILURE); }
    printf("USN: "); readLine(p->usn,sizeof p->usn);
    printf("Name: "); readLine(p->name,sizeof p->name);
    do { printf("Semester (1-8): "); if (scanf("%d",&p->sem)!=1) { free(p); return NULL; } while(getchar()!='\n'); } while(p->sem<1||p->sem>8);
    printf("Department: "); readLine(p->dept,sizeof p->dept); return p;
}
void insertEnd(void) {
    Student *p=createNode(); if (!p) return;
    if (!head) head=p; else { Student *q=head; while(q->next) q=q->next; q->next=p; }
    puts("Student added.");
}
void display(void) {
    if (!head) { puts("No student records."); return; }
    puts("USN | Name | Semester | Department");
    for (Student *p=head;p;p=p->next) printf("%s | %s | %d | %s\n",p->usn,p->name,p->sem,p->dept);
}
void bySemester(void) {
    int sem,found=0; printf("Semester: "); if(scanf("%d",&sem)!=1)return; while(getchar()!='\n');
    for(Student*p=head;p;p=p->next) if(p->sem==sem){printf("%s | %s | %s\n",p->usn,p->name,p->dept);found=1;}
    if(!found) puts("No matching students.");
}
void insertAfter(void) {
    char name[60]; if(!head){puts("List empty.");return;}
    printf("Insert after which student name? "); readLine(name,sizeof name);
    Student*p=head; while(p && strcasecmp(p->name,name))p=p->next;
    if(!p){puts("Student not found.");return;}
    puts("Enter new student's details:"); Student*n=createNode(); if(!n)return; n->next=p->next;p->next=n;puts("Inserted.");
}
void deleteRecord(void) {
    int mode; char key[60]; printf("Delete by 1.USN 2.Name: "); if(scanf("%d",&mode)!=1)return; while(getchar()!='\n');
    if(mode!=1&&mode!=2){puts("Invalid option.");return;}
    printf("Value: "); readLine(key,sizeof key);
    Student*p=head,*prev=NULL;
    while(p) {
        int ok= mode==1 ? !strcasecmp(p->usn,key) : !strcasecmp(p->name,key);
        if(ok){if(prev)prev->next=p->next;else head=p->next;free(p);puts("Deleted.");return;}
        prev=p;p=p->next;
    }
    puts("Record not found.");
}
void cleanup(void){while(head){Student*p=head;head=head->next;free(p);}}
int main(void) {
    int ch,n;
    do {
        puts("\n1.Create N records 2.Add one 3.Display all 4.Display by semester 5.Insert after name 6.Delete 7.Exit");
        printf("Choice: "); if(scanf("%d",&ch)!=1)break; while(getchar()!='\n');
        switch(ch){
            case 1: printf("How many? "); if(scanf("%d",&n)!=1)break; while(getchar()!='\n'); if(n<0)n=0; for(int i=0;i<n;++i)insertEnd();break;
            case 2: insertEnd();break; case 3: display();break; case 4: bySemester();break;
            case 5: insertAfter();break;case 6:deleteRecord();break;case 7:break;default:puts("Invalid choice.");
        }
    }while(ch!=7);
    cleanup();return 0;
}

