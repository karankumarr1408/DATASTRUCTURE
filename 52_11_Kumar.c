#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct Node { int val; struct Node *next; } Node;
Node *top = NULL;

void push(int v){ Node*n=malloc(sizeof(Node)); n->val=v; n->next=top; top=n; }
int pop(){ if(!top){ printf("Underflow\n"); exit(1);} Node*t=top; int v=t->val; top=t->next; free(t); return v; }

int apply(int a, int b, char op){
    switch(op){ case '+': return a+b; case '-': return a-b; case '*': return a*b; case '/': return b? a/b : (printf("Div0\n"), exit(1),0);
                case '^': { int r=1; for(int i=0;i<b;i++) r*=a; return r; } default: printf("Bad op\n"); exit(1); }
}

int evalPostfix(const char *s){
    for(int i=0; s[i]; i++){
        if (isspace(s[i])) continue;
        if (isdigit(s[i])) { int num=0;
            while(isdigit(s[i])) { num = num*10 + (s[i]-'0'); i++; }
            push(num); i--;
        } else {
            int b=pop(), a=pop();
            push(apply(a,b,s[i]));
        }
    }
    return pop();
}

int main(){
    char expr[256];
    printf("Enter postfix (e.g., \"12 3 + 4 *\"): ");
    fgets(expr, sizeof(expr), stdin);
    printf("Result: %d\n", evalPostfix(expr));
    return 0;
}
