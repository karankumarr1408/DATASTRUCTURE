#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ALPHABET 26


struct TrieNode {
    struct TrieNode* children[ALPHABET];
    bool isEndOfWord;
};


struct TrieNode* createNode() {
    struct TrieNode* node = (struct TrieNode*)malloc(sizeof(struct TrieNode));
    node->isEndOfWord = false;

    for (int i = 0; i < ALPHABET; i++)
        node->children[i] = NULL;

    return node;
}


void insert(struct TrieNode* root, char* word) {
    struct TrieNode* curr = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if (curr->children[index] == NULL)
            curr->children[index] = createNode();

        curr = curr->children[index];
    }

    curr->isEndOfWord = true;
}


bool search(struct TrieNode* root, char* word) {
    struct TrieNode* curr = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if (curr->children[index] == NULL)
            return false;

        curr = curr->children[index];
    }

    return curr->isEndOfWord;
}

int main() {
    struct TrieNode* root = createNode();
    int n;
    char word[50];

    printf("Enter number of words to insert: ");
    scanf("%d", &n);

    printf("Enter words (lowercase):\n");
    for (int i = 0; i < n; i++) {
        scanf("%s", word);
        insert(root, word);
    }

    printf("\nEnter word to search: ");
    scanf("%s", word);

    if (search(root, word))
        printf("\n'%s' found in Trie\n", word);
    else
        printf("\n'%s' NOT found in Trie\n", word);

    return 0;
}

