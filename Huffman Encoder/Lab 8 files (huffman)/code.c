#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SYMBOLS 255
#define MAX_LEN     100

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
        symbol = (unsigned char)root->symbol;
        len = depth;
        code[symbol][len] = '\0';
        struct tnode* curr = root;
        for (int i = len - 1; i >= 0; i--) {
            if (curr->parent && curr->parent->left == curr)
                code[symbol][i] = '0';
            else
                code[symbol][i] = '1';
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

void encode_file(FILE* fin, FILE* fout, long* encoded_bits) {
    int ch;
    while ((ch = fgetc(fin)) != EOF) {
        fprintf(fout, "%s", code[ch]);
        *encoded_bits += strlen(code[ch]);
    }
}

int main() {
    FILE* book = fopen("book.txt", "r");
    if (!book) {
        printf("Error: book.txt not found.\n");
        return 1;
    }

    float total = 0;
    int freq[MAX_SYMBOLS] = {0};
    int ch;

    while ((ch = fgetc(book)) != EOF) {
        freq[ch]++;
        total++;
    }
    fclose(book);

    for (int i = 0; i < MAX_SYMBOLS; i++) {
        if (freq[i]) {
            pq_insert(talloc(i, freq[i] / total));
        }
    }

    while (qhead && qhead->next) {
        struct tnode* lc = pq_pop();
        struct tnode* rc = pq_pop();
        struct tnode* p = talloc(0, lc->freq + rc->freq);
        p->left = lc;
        p->right = rc;
        lc->parent = rc->parent = p;
        p->isleaf = 0;
        pq_insert(p);
    }

    root = pq_pop();
    generate_code(root, 0);

    FILE* codef = fopen("code.txt", "w");
    if (!codef) {
        printf("Failed to open code.txt\n");
        return 1;
    }
    dump_code(codef);
    fclose(codef);

    FILE* encodedf = fopen("encoded.txt", "w");
    if (!encodedf) {
        printf("Failed to open encoded.txt\n");
        return 1;
    }

    book = fopen("book.txt", "r");
    if (!book) {
        printf("Failed to reopen book.txt\n");
        return 1;
    }

    long encoded_bits = 0;
    encode_file(book, encodedf, &encoded_bits);
    fclose(book);
    fclose(encodedf);

    long original_bits = (long)(total * 8);
    printf("Original bits  : %ld\n", original_bits);
    printf("Encoded bits   : %ld\n", encoded_bits);
    printf("Compression Ratio = %.2f%%\n", (100.0 * encoded_bits / original_bits));

    return 0;
}

