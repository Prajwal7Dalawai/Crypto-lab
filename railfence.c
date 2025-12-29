#include <stdio.h>
#include <string.h>

void encrypt(char *text, int rails, char *cipher) {
    int len = strlen(text), k = 0;

    for (int r = 0; r < rails; r++) {
        int row = 0, down = 1;

        for (int i = 0; i < len; i++) {
            if (row == r)
                cipher[k++] = text[i];

            if (row == 0)
                down = 1;
            else if (row == rails - 1)
                down = 0;

            row += down ? 1 : -1;
        }
    }
    cipher[k] = '\0';
}

void decrypt(char *cipher, int rails, char *text) {
    int len = strlen(cipher);
    char rail[10][200];
    int count[10] = {0};

    int row = 0, down = 1;
    for (int i = 0; i < len; i++) {
        count[row]++;

        if (row == 0)
            down = 1;
        else if (row == rails - 1)
            down = 0;

        row += down ? 1 : -1;
    }

    int idx = 0;
    for (int r = 0; r < rails; r++)
        for (int c = 0; c < count[r]; c++)
            rail[r][c] = cipher[idx++];

    int pos[10] = {0};
    row = 0;
    down = 1;

    for (int i = 0; i < len; i++) {
        text[i] = rail[row][pos[row]++];

        if (row == 0)
            down = 1;
        else if (row == rails - 1)
            down = 0;

        row += down ? 1 : -1;
    }
    text[len] = '\0';
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fenc = fopen("encrypt.txt", "w");
    FILE *fdec = fopen("decrypt.txt", "w");

    char text[200], cipher[200], decrypted[200];
    int rails = 3;

    fgets(text, sizeof(text), fin);
    text[strcspn(text, "\n")] = '\0';

    encrypt(text, rails, cipher);
    fprintf(fenc, "%s", cipher);

    decrypt(cipher, rails, decrypted);
    fprintf(fdec, "%s", decrypted);

    fclose(fin);
    fclose(fenc);
    fclose(fdec);

    return 0;
}
