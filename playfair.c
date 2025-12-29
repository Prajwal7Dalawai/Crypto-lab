#include <stdio.h>
#include <string.h>
#include <ctype.h>

void clean(char *s) {
    int k = 0;
    for (int i = 0; s[i]; i++)
        if (isalpha(s[i])) s[k++] = toupper(s[i]);
    s[k] = '\0';
}

void prepareKey(char *key, char table[5][5]) {
    int used[26] = {0}, k = 0;
    used['J'-'A'] = 1;
    for (int i = 0; key[i]; i++) {
        int c = key[i] - 'A';
        if (!used[c]) {
            table[k/5][k%5] = key[i];
            used[c] = 1;
            k++;
        }
    }
    for (int i = 0; i < 26; i++) {
        if (!used[i]) {
            table[k/5][k%5] = 'A' + i;
            used[i] = 1;
            k++;
        }
    }
}

void prepareText(char *s, char *out) {
    int k = 0;
    for (int i = 0; s[i]; i++) {
        char c = (s[i] == 'J') ? 'I' : s[i];
        if (k > 0 && out[k-1] == c) out[k++] = 'X';
        out[k++] = c;
    }
    if (k % 2 != 0) out[k++] = 'X';
    out[k] = '\0';
}

void find(char table[5][5], char c, int *r, int *c2) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (table[i][j] == c) { *r = i; *c2 = j; return; }
}

void encryptPair(char table[5][5], char a, char b, char *x, char *y) {
    int r1,c1,r2,c2;
    find(table, a, &r1, &c1);
    find(table, b, &r2, &c2);
    if (r1 == r2) {
        *x = table[r1][(c1+1)%5];
        *y = table[r2][(c2+1)%5];
    } else if (c1 == c2) {
        *x = table[(r1+1)%5][c1];
        *y = table[(r2+1)%5][c2];
    } else {
        *x = table[r1][c2];
        *y = table[r2][c1];
    }
}

void decryptPair(char table[5][5], char a, char b, char *x, char *y) {
    int r1,c1,r2,c2;
    find(table, a, &r1, &c1);
    find(table, b, &r2, &c2);
    if (r1 == r2) {
        *x = table[r1][(c1+4)%5];
        *y = table[r2][(c2+4)%5];
    } else if (c1 == c2) {
        *x = table[(r1+4)%5][c1];
        *y = table[(r2+4)%5][c2];
    } else {
        *x = table[r1][c2];
        *y = table[r2][c1];
    }
}

void encryptFile(const char *in, const char *out, const char *keyIn) {
    char text[5000], prep[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(text, sizeof(text), fin);
    clean(text);

    char key[500];
    strcpy(key, keyIn);
    clean(key);

    char table[5][5];
    prepareKey(key, table);
    prepareText(text, prep);

    for (int i = 0; prep[i]; i += 2) {
        char x, y;
        encryptPair(table, prep[i], prep[i+1], &x, &y);
        fputc(x, fout);
        fputc(y, fout);
    }

    fclose(fin);
    fclose(fout);
}

void decryptFile(const char *in, const char *out, const char *keyIn) {
    char text[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(text, sizeof(text), fin);
    clean(text);

    char key[500];
    strcpy(key, keyIn);
    clean(key);

    char table[5][5];
    prepareKey(key, table);

    for (int i = 0; text[i]; i += 2) {
        char x, y;
        decryptPair(table, text[i], text[i+1], &x, &y);
        fputc(x, fout);
        fputc(y, fout);
    }

    fclose(fin);
    fclose(fout);
}

int main() {
    encryptFile("input.txt", "encrypt.txt", "KEYWORD");
    decryptFile("encrypt.txt", "decrypt.txt", "KEYWORD");
    return 0;
}
