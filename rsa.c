#include<stdio.h>

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

long long modinv(long long e, long long phi){
    long long t = 0, newt = 1, r = phi, newr = e;
    while(newr!=0){
        long long q = r/newr;
        long long temp = newt;
        newt = t - q*newt;
        t = temp;
        temp = newr;
        newr = r - q*newr;
        r = temp;
    }
    if(r>1) return -1;
    if(t<0) return t+=phi;
    return t;
}

long long modexp(long long a, long long e, long long m){
    long long r = 1;
    while(e){
        if(1 & e) r = (a*r)%m;
        a = (a*a)%m;
        e>>=1;
    }
    return r;
}

void encryptRSA(const char *in, const char *en, long long n, long long d){
     printf("Beginning encryption....\n");
    printf("Openinf files %s and %s.\n", in,en);
    FILE *fin = fopen(in,"rb");
    FILE *fen = fopen(en,"wb");
    if(fin == NULL || fen == NULL){
        printf("Invalid files entered!!\n");
        return;
    }
    int ch;
    printf("Encrypting....\n");
    while((ch = fgetc(fin)) != EOF){
        long long c = modexp(ch,d,n);
        fwrite(&c,sizeof(long long),1,fen);
    }
    fclose(fin);
    fclose(fen);
    printf("Finished encrypting the file. Check %s for encrypted contents\n", en);
}

void decryptRSA(const char *en, const char *dec, long long n, long long e){
    printf("Opening files %s and %s.\n", en,dec);
    printf("Beginning decryption....\n");
    FILE *fen = fopen(en,"rb");
    FILE *fdec = fopen(dec,"wb");
    if(fdec == NULL || fen == NULL){
        printf("Invalid files entered!!\n");
        return;
    }
    long long c;
    printf("decrypting.....\n");
    while(fread(&c,sizeof(long long),1,fen)){
        long long m = modexp(c,e,n);
        fputc((char)m,fdec);
    }
    fclose(fen);
    fclose(fdec);
    printf("Finished decrypting the file. Check %s.txt for encrypted contents\n", dec);
}

int main(){
    long long p,q,n,phi,d,e;
    char input[20],encrypt[20],decrypt[20];
    printf("Enter Value of prime no p: ");
    scanf("%lld",&p);
    printf("Enter Value of prime no q: ");
    scanf("%lld",&q);
    phi = (p-1)*(q-1);
    n = p*q;
    printf("Enter the value of d: ");
    scanf("%lld",&d);
    if(gcd(d,phi) != 1){
        printf("Invalid value of d\n");
        return 0;
    }
    e = modinv(d,phi);
    if(e == -1){
        printf("Invalid value of e calculated.\n");
        return 0;
    }
    printf("Enter the name of input file: ");
    scanf("%s", input);
    printf("Enter the name of ecryption file file: ");
    scanf("%s", encrypt);
    printf("Enter the name of decryption file: ");
    scanf("%s", decrypt);
    encryptRSA(input,encrypt,n,d);
    decryptRSA(encrypt,decrypt,n,e);
    return 0;
}