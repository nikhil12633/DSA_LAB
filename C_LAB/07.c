#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 256
int isop(char c) { return c=='+' || c=='-' || c=='*' || c=='/' || c=='%' || c=='^'; }
int prec(char c) { if (c=='^') return 3; if (c=='*'||c=='/'||c=='%') return 2; if (c=='+'||c=='-') return 1; return 0; }
int openb(char c) { return c=='('||c=='['||c=='{'; }
int closeb(char c) { return c==')'||c==']'||c=='}'; }
int match(char a,char b) { return (a=='('&&b==')')||(a=='['&&b==']')||(a=='{'&&b=='}'); }
int validate(const char *s) {
    char st[MAX]; int top=-1, expect=1;
    for (int i=0;s[i];++i) {
        unsigned char c=(unsigned char)s[i]; if (isspace(c)) continue;
        if (isalnum(c)) { if (!expect) return 0; expect=0; }
        else if (openb(c)) { if (!expect || top==MAX-1) return 0; st[++top]=(char)c; }
        else if (closeb(c)) { if (expect || top<0 || !match(st[top--],(char)c)) return 0; expect=0; }
        else if (isop(c)) { if (expect) return 0; expect=1; }
        else return 0;
    }
    return top==-1 && !expect;
}
int convert(const char *in,char *out) {
    char st[MAX]; int top=-1,j=0;
    for (int i=0;in[i];++i) {
        char c=in[i]; if (isspace((unsigned char)c)) continue;
        if (isalnum((unsigned char)c)) out[j++]=c;
        else if (openb(c)) st[++top]=c;
        else if (closeb(c)) { while (top>=0 && !openb(st[top])) out[j++]=st[top--]; --top; }
        else if (isop(c)) {
            while (top>=0 && isop(st[top]) &&
                   ((c!='^' && prec(c)<=prec(st[top])) || (c=='^' && prec(c)<prec(st[top]))))
                out[j++]=st[top--];
            st[++top]=c;
        }
    }
    while (top>=0) out[j++]=st[top--];
    out[j]='\0'; return j;
}
int main(void) {
    char in[MAX],out[MAX];
    printf("Infix expression (single-character operands): ");
    if (!fgets(in,sizeof in,stdin)) return 0;
    in[strcspn(in,"\n")]='\0';
    if (!validate(in)) puts("Invalid expression or bracket nesting.");
    else { convert(in,out); printf("Postfix: %s\n",out); }
    return 0;
}

