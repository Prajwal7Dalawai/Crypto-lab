#include <stdio.h>
#include <string.h>
#include <ctype.h>

void clean(char *s) {
    int k = 0;
    for (int i = 0; s[i]; i++)
        if (isalpha(s[i])) s[k++] = toupper(s[i]);
    s[k] = '\0';
}

void repeatKey(char *key, int len) {
    int klen = strlen(key);
    for (int i = klen; i < len; i++)
        key[i] = key[i - klen];
    key[len] = '\0';
}

void encryptFile(const char *in, const char *out, const char *keyIn) {
    char text[5000], key[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(text, sizeof(text), fin);
    strcpy(key, keyIn);

    clean(text);
    clean(key);

    int L = strlen(text);
    repeatKey(key, L);

    for (int i = 0; i < L; i++) {
        int p = text[i] - 'A';
        int k = key[i] - 'A';
        int c = (p + k) % 26;
        fputc(c + 'A', fout);
    }

    fclose(fin);
    fclose(fout);
}

void decryptFile(const char *in, const char *out, const char *keyIn) {
    char text[5000], key[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(text, sizeof(text), fin);
    strcpy(key, keyIn);

    clean(text);
    clean(key);

    int L = strlen(text);
    repeatKey(key, L);

    for (int i = 0; i < L; i++) {
        int c = text[i] - 'A';
        int k = key[i] - 'A';
        int p = (c - k + 26) % 26;
        fputc(p + 'A', fout);
    }

    fclose(fin);
    fclose(fout);
}

int main() {
    encryptFile("input.txt", "encrypt.txt", "KEY");
    decryptFile("encrypt.txt", "decrypt.txt", "KEY");
    return 0;
}
