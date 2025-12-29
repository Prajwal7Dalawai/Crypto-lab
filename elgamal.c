#include<stdio.h>

long long modexp(long long b, long long e, long long m){
    long long r = 1;
    while(e){
        if(e & 1) r = (r*b)%m;
        b = (b*b)%m;
        e>>=1;
    }
    return r;
}

long long modinv(long long a,long long m){
    for(long long i = 1; i<a; i++){
        if((a*i)%m == 1) return i;
    }
    return -1;
}

void encryptElgamal(const char *in, const char *en, long long yb, long long k, long long g, long long p){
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
        long long a = modexp(g,k,p);
        long long b = (modexp(yb,k,p)*ch)%p;
        fwrite(&a,sizeof(long long),1,fen);
        fwrite(&b,sizeof(long long),1,fen);
    }
    fclose(fin);
    fclose(fen);
    printf("Finished encrypting the file. Check %s.txt for encrypted contents\n", en);
}

void decryptElgamal(const char *en, const char *dec, long long xb, long long p){
    printf("Opening files %s and %s.\n", en,dec);
    printf("Beginning decryption....\n");
    FILE *fen = fopen(en,"rb");
    FILE *fdec = fopen(dec,"wb");
    if(fdec == NULL || fen == NULL){
        printf("Invalid files entered!!\n");
        return;
    }
    long long a,b;
    printf("Decrypting....\n");
    while(fread(&a,sizeof(long long),1,fen)){
        fread(&b,sizeof(long long),1,fen);
        long long s = modexp(a,xb,p);
        long long m = (b*modinv(s,p))%p;
        fputc((char)m,fdec);
    }
    fclose(fen);
    fclose(fdec);
    printf("Finished decrypting the file. Check %s.txt for encrypted contents\n", dec);
}

int main(){
    long long p,g,xa,xb,k,ya,yb;
    char input[20],encrypt[20],decrypt[20];
    printf("Enter Value of Xa: ");
    scanf("%lld",&xa);
    printf("Enter Value of Xb: ");
    scanf("%lld",&xb);
    printf("Enter Value of generator g: ");
    scanf("%lld",&g);
    printf("Enter Value of prime no p: ");
    scanf("%lld",&p);
    printf("Enter Value of k: ");
    scanf("%lld",&k);
    ya = modexp(g,xa,p);
    yb = modexp(g,xb,p);
    printf("Enter the name of input file:");
    scanf("%s", input);
    printf("Enter the name of ecryption file file:");
    scanf("%s", encrypt);
    printf("Enter the name of decryption file:");
    scanf("%s", decrypt);
    encryptElgamal(input,encrypt,yb,k,g,p);
    decryptElgamal(encrypt,decrypt,xb,p);
    return 0;
}