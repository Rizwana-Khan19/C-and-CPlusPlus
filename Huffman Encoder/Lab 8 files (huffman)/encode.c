// ============================
// TASK 2: Huffman Encoder
// ============================
// CODE: encoder.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 255
#define MAX_LEN     10

struct tnode {
    struct tnode* left;
    struct tnode* right;
    struct tnode* parent;
    struct tnode* next;
    float freq;
    int isleaf;
    char symbol;
};

char code[MAX_SYMBOLS][MAX_LEN];
struct tnode* root = NULL;
struct tnode* qhead = NULL;

struct tnode* talloc(int symbol, float freq) {
    struct tnode* p = (struct tnode*)malloc(sizeof(struct tnode));
    if (p != NULL) {
        p->left = p->right = p->parent = p->next = NULL;
        p->symbol = symbol;
        p->freq = freq;
        p->isleaf = 1;
    }
    return p;
}

void pq_insert(struct tnode* p) {
    struct tnode* curr = qhead;
    struct tnode* prev = NULL;

    if (qhead == NULL) {
        qhead = p;
        return;
    }
    while (curr && curr->freq < p->freq) {
        prev = curr;
        curr = curr->next;
    }
    if (prev == NULL) {
        p->next = qhead;
        qhead = p;
    } else {
        p->next = curr;
        prev->next = p;
    }
}

struct tnode* pq_pop() {
    struct tnode* p = qhead;
    if (qhead != NULL) {
        qhead = qhead->next;
        p->next = NULL;
    }
    return p;
}

void generate_code(struct tnode* root, int depth) {
    int symbol;
    int len;
    if (root->isleaf) {
        symbol = root->symbol;
        len = depth;
        code[symbol][len] = 0;
        struct tnode* curr = root;
        for (int i = len - 1; i >= 0; i--) {
            if (curr->parent && curr->parent->left == curr) code[symbol][i] = '0';
            else code[symbol][i] = '1';
            curr = curr->parent;
        }
    } else {
        if (root->left) generate_code(root->left, depth + 1);
        if (root->right) generate_code(root->right, depth + 1);
    }
}

void dump_code(FILE* fp) {
    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (code[i][0]) fprintf(fp, "%c %s\n", i, code[i]);
    }
}

void encode(char* str, FILE* fout) {
    while (*str) {
        fprintf(fout, "%s", code[*str]);
        str++;
    }
}

int main() {
    struct tnode* p = NULL;
    struct tnode* lc, * rc;
    float freq[] = {0.01,0.04,0.05,0.11,0.19,0.20,0.4};
    int NCHAR = 7;
    int i = 0;
    const char* CODE_FILE = "code.txt";
    const char* OUT_FILE = "encoded.txt";
    FILE* fout = NULL;

    memset(code, 0, sizeof(code));

    for (i = 0; i < NCHAR; i++) {
        pq_insert(talloc('a' + i, freq[i]));
    }

    for (i = 0; i < NCHAR - 1; i++) {
        lc = pq_pop();
        rc = pq_pop();
        p = talloc(0, lc->freq + rc->freq);
        lc->parent = rc->parent = p;
        p->left = lc;
        p->right = rc;
        p->isleaf = 0;
        pq_insert(p);
    }

    root = pq_pop();
    generate_code(root, 0);

    fout = fopen(CODE_FILE, "w");
    dump_code(stdout);
    dump_code(fout);
    fclose(fout);

    fout = fopen(OUT_FILE, "w");
    encode("abbacafebad", stdout);
    encode("abbacafebad", fout);
    fclose(fout);

    return 0;
}

// ============================
// EXPLANATION - TASK 2
// ============================
// 1. pq_insert(): Inserts a node in the linked list priority queue sorted by frequency.
// 2. pq_pop(): Removes the node with the smallest frequency (front of the queue).
// 3. generate_code(): Traverses the tree using parent pointers to build binary code for each symbol.
// 4. dump_code(): Saves the symbol-code pairs to code.txt.
// 5. encode(): Converts input string into Huffman code and saves to encoded.txt.




