#include <stdio.h>
#include <ctype.h>

void encrypt(char *text, int key) {
    for (int i = 0; text[i]; i++) {
        if (isalpha(text[i])) {
            char base = isupper(text[i]) ? 'A' : 'a';
            text[i] = (text[i] - base + key) % 26 + base;
        }
    }
}

void decrypt(char *text, int key) {
    encrypt(text, 26 - key);
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fenc = fopen("encrypted.txt", "w");
    FILE *fdec = fopen("decrypted.txt", "w");

    char text[200];
    int key = 3;

    fgets(text, sizeof(text), fin);

    encrypt(text, key);
    fprintf(fenc, "%s", text);

    decrypt(text, key);
    fprintf(fdec, "%s", text);

    fclose(fin);
    fclose(fenc);
    fclose(fdec);

    return 0;
}
