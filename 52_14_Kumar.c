
#include <stdio.h>
#include <stdlib.h>

// Node structure
typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

// Create new node
Node* newNode(int k) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->key = k;
    n->left = n->right = NULL;
    return n;
}

// Insert into BST
Node* insert(Node* root, int k) {
    if (!root) return newNode(k);
    if (k < root->key) root->left = insert(root->left, k);
    else if (k > root->key) root->right = insert(root->right, k);
    return root;
}

// Traversals
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

// BFS (level-order)
typedef struct QNode { Node* n; struct QNode* next; } QNode;
QNode *qh=NULL, *qt=NULL;
void qpush(Node* n) {
    QNode* q = (QNode*)malloc(sizeof(QNode));
    q->n = n; q->next = NULL;
    if (!qt) qh = qt = q;
    else { qt->next = q; qt = q; }
}
Node* qpop() {
    if (!qh) return NULL;
    QNode* t = qh; Node* n = t->n;
    qh = qh->next; if (!qh) qt=NULL;
    free(t); return n;
}
int qempty() { return qh==NULL; }

void bfs(Node* root) {
    if (!root) return;
    qpush(root);
    while (!qempty()) {
        Node* n = qpop();
        printf("%d ", n->key);
        if (n->left) qpush(n->left);
        if (n->right) qpush(n->right);
    }
}

// DFS (iterative preorder)
void dfs(Node* root) {
    if (!root) return;
    Node* stack[100]; int top=-1;
    stack[++top] = root;
    while (top!=-1) {
        Node* n = stack[top--];
        printf("%d ", n->key);
        if (n->right) stack[++top] = n->right;
        if (n->left) stack[++top] = n->left;
    }
}

// Mirror tree
void mirror(Node* root) {
    if (!root) return;
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;
    mirror(root->left);
    mirror(root->right);
}

// Utility functions
Node* find(Node* root, int k) {
    while (root) {
        if (k < root->key) root = root->left;
        else if (k > root->key) root = root->right;
        else return root;
    }
    return NULL;
}

Node* findParent(Node* root, int k) {
    Node* parent = NULL;
    while (root && root->key != k) {
        parent = root;
        if (k < root->key) root = root->left;
        else root = root->right;
    }
    return root ? parent : NULL;
}

Node* findSibling(Node* root, int k) {
    Node* parent = findParent(root, k);
    if (!parent) return NULL;
    if (parent->left && parent->left->key == k) return parent->right;
    if (parent->right && parent->right->key == k) return parent->left;
    return NULL;
}

Node* findGrandparent(Node* root, int k) {
    Node* parent = findParent(root, k);
    if (!parent) return NULL;
    return findParent(root, parent->key);
}

Node* findUncle(Node* root, int k) {
    Node* gp = findGrandparent(root, k);
    if (!gp) return NULL;
    Node* parent = findParent(root, k);
    if (gp->left && gp->left == parent) return gp->right;
    if (gp->right && gp->right == parent) return gp->left;
    return NULL;
}

void printChildren(Node* root, int k) {
    Node* n = find(root, k);
    if (!n) { printf("Node not found\n"); return; }
    printf("Children of %d: ", k);
    if (n->left) printf("%d ", n->left->key);
    if (n->right) printf("%d ", n->right->key);
    printf("\n");
}

// Demo main
int main() {
    int arr[] = {8,3,10,1,6,14,4,7,13};
    Node* root = NULL;
    for (int i=0; i<9; i++) root = insert(root, arr[i]);

    printf("Inorder: "); inorder(root); printf("\n");
    printf("Preorder: "); preorder(root); printf("\n");
    printf("Postorder: "); postorder(root); printf("\n");

    printf("BFS: "); bfs(root); printf("\n");
    printf("DFS: "); dfs(root); printf("\n");

    printChildren(root, 6);
    Node* sib = findSibling(root, 6);
    printf("Sibling of 6: %s\n", sib ? (printf("%d\n", sib->key), "") : "None");
    Node* par = findParent(root, 6);
    printf("Parent of 6: %d\n", par ? par->key : -1);
    Node* gp = findGrandparent(root, 6);
    printf("Grandparent of 6: %d\n", gp ? gp->key : -1);
    Node* unc = findUncle(root, 6);
    printf("Uncle of 6: %d\n", unc ? unc->key : -1);

    mirror(root);
    printf("Mirror BFS: "); bfs(root); printf("\n");

    return 0;
}
