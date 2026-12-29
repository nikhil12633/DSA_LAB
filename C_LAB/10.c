#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Node { int key,height; char info[100]; struct Node *left,*right; } Node;
int height(Node*n){return n?n->height:0;} int max(int a,int b){return a>b?a:b;}
Node* make(int k,const char*s){Node*n=calloc(1,sizeof*n);if(!n){perror("calloc");exit(1);}n->key=k;snprintf(n->info,sizeof n->info,"%s",s);n->height=1;return n;}
Node* rightRotate(Node*y){Node*x=y->left,*t=x->right;x->right=y;y->left=t;y->height=1+max(height(y->left),height(y->right));x->height=1+max(height(x->left),height(x->right));return x;}
Node* leftRotate(Node*x){Node*y=x->right,*t=y->left;y->left=x;x->right=t;x->height=1+max(height(x->left),height(x->right));y->height=1+max(height(y->left),height(y->right));return y;}
int balance(Node*n){return n?height(n->left)-height(n->right):0;}
Node* insert(Node*n,int k,const char*s){
    if(!n)return make(k,s);
    if(k<n->key)n->left=insert(n->left,k,s);else if(k>n->key)n->right=insert(n->right,k,s);else{snprintf(n->info,sizeof n->info,"%s",s);return n;}
    n->height=1+max(height(n->left),height(n->right));int b=balance(n);
    if(b>1&&k<n->left->key)return rightRotate(n);
    if(b< -1&&k>n->right->key)return leftRotate(n);
    if(b>1&&k>n->left->key){n->left=leftRotate(n->left);return rightRotate(n);}
    if(b< -1&&k<n->right->key){n->right=rightRotate(n->right);return leftRotate(n);}
    return n;
}
Node* search(Node*n,int k){if(!n||n->key==k)return n;return k<n->key?search(n->left,k):search(n->right,k);}
void inorder(Node*n){if(n){inorder(n->left);printf("%d : %s\n",n->key,n->info);inorder(n->right);}}
void hierarchy(Node*n,int level){if(n){for(int i=0;i<level;++i)printf("  ");printf("%d - %s\n",n->key,n->info);hierarchy(n->left,level+1);hierarchy(n->right,level+1);}}
void freeTree(Node*n){if(n){freeTree(n->left);freeTree(n->right);free(n);}}
int main(void){
    Node*root=NULL;int ch,k;char info[100];
    do{puts("\n1.Insert/update 2.Display sorted 3.Display hierarchy 4.Search 5.Exit");printf("Choice: ");if (scanf("%d", &ch) != 1) break;
        while (getchar() != '\n') {}
        if(ch==1){printf("Numeric key: ");if(scanf("%d",&k)!=1)break;while(getchar()!='\n');printf("Information: ");if(!fgets(info,sizeof info,stdin))break;info[strcspn(info,"\n")]=0;root=insert(root,k,info);}
        else if(ch==2)inorder(root);
        else if(ch==3)hierarchy(root,0);
        else if(ch==4){printf("Key to search: ");if(scanf("%d",&k)!=1)break;Node*p=search(root,k);if(p)printf("Found: %d - %s\n",p->key,p->info);else puts("Not found.");}
        else if(ch!=5)puts("Invalid choice.");
    }while(ch!=5);freeTree(root);return 0;
}

