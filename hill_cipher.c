#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MOD 26

int modInverse(int a) {
    a = (a % MOD + MOD) % MOD;
    for(int i=1; i<MOD; i++){
        if((a*i) % MOD == 1) return i;
    }
    return -1;
}

int determinant3x3(int k[3][3]) {
    int d = 
    k[0][0]*((k[1][1]*k[2][2]) - (k[2][1]*k[1][2]))-
    k[0][1]*(k[1][0]*k[2][2]-k[1][2]*k[2][0]) +
        k[0][2]*(k[1][0]*k[2][1]-k[1][1]*k[2][0]);
    return (d % MOD + MOD) % MOD;
}

int inverseMatrix3x3(int k[3][3], int inv[3][3]) {
    int det = determinant3x3(k);
    int detInv = modInverse(det);
    if (detInv == -1) return 0;

    int a[3][3];
    a[0][0] =  (k[1][1]*k[2][2] - k[1][2]*k[2][1]);
    a[0][1] = -(k[1][0]*k[2][2] - k[1][2]*k[2][0]);
    a[0][2] =  (k[1][0]*k[2][1] - k[1][1]*k[2][0]);

    a[1][0] = -(k[0][1]*k[2][2] - k[0][2]*k[2][1]);
    a[1][1] =  (k[0][0]*k[2][2] - k[0][2]*k[2][0]);
    a[1][2] = -(k[0][0]*k[2][1] - k[0][1]*k[2][0]);

    a[2][0] =  (k[0][1]*k[1][2] - k[0][2]*k[1][1]);
    a[2][1] = -(k[0][0]*k[1][2] - k[0][2]*k[1][0]);
    a[2][2] =  (k[0][0]*k[1][1] - k[0][1]*k[1][0]);

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            inv[i][j] = ((a[j][i] * detInv) % MOD + MOD) % MOD;

    return 1;
}

void cleanText(char *t) {
    int k = 0;
    for (int i = 0; t[i]; i++)
        if (isalpha(t[i])) t[k++] = toupper(t[i]);
    t[k] = '\0';
}

void matrixMultiply(int k[3][3], int v[3], int r[3]) {
    for (int i = 0; i < 3; i++) {
        r[i] = 0;
        for (int j = 0; j < 3; j++)
            r[i] += k[i][j] * v[j];
        r[i] = (r[i] % MOD + MOD) % MOD;
    }
}

void encryptFile(const char *in, const char *out, int k[3][3]) {
    char t[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(t, sizeof(t), fin);
    cleanText(t);

    int L = strlen(t);
    while (L % 3 != 0) t[L++] = 'X';
    t[L] = '\0';

    int v[3], r[3];
    for (int i = 0; i < L; i += 3) {
        v[0] = t[i] - 'A';
        v[1] = t[i+1] - 'A';
        v[2] = t[i+2] - 'A';
        matrixMultiply(k, v, r);
        fprintf(fout, "%c%c%c", r[0]+'A', r[1]+'A', r[2]+'A');
    }

    fclose(fin);
    fclose(fout);
}

void decryptFile(const char *in, const char *out, int k[3][3]) {
    char t[5000];
    FILE *fin = fopen(in, "r");
    FILE *fout = fopen(out, "w");
    fgets(t, sizeof(t), fin);
    cleanText(t);

    int L = strlen(t);

    int inv[3][3];
    if (!inverseMatrix3x3(k, inv)) return;

    int v[3], r[3];
    for (int i = 0; i < L; i += 3) {
        v[0] = t[i] - 'A';
        v[1] = t[i+1] - 'A';
        v[2] = t[i+2] - 'A';
        matrixMultiply(inv, v, r);
        fprintf(fout, "%c%c%c", r[0]+'A', r[1]+'A', r[2]+'A');
    }

    fclose(fin);
    fclose(fout);
}

int main() {
    int key[3][3] = {
        {6,24,1},
        {13,16,10},
        {20,17,15}
    };

    encryptFile("input.txt", "encrypt.txt", key);
    decryptFile("encrypt.txt", "decrypt.txt", key);

    return 0;
}
