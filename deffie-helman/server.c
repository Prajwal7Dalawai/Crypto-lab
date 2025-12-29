#include<stdio.h>
#include<unistd.h>
#include<arpa/inet.h>

long long modexp(long long b, long long e, long long m){
	long long r=1;
	while(e){
		if(e & 1) r = (b*r) % m;
		b = (b*b) % m;
		e>>=1;
	}
	return r;
}

int main(){
	int sock = socket(AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(8080);
	addr.sin_addr.s_addr = INADDR_ANY;

	bind(sock,(struct sockaddr*)&addr, sizeof(addr));
	listen(sock,1);

	int client = accept(sock,NULL,NULL);
	long long p,g,xa,ya;
	printf("Enter the value of p: ");
	scanf("%lld",&p);
	printf("Enter the value of g: ");
	scanf("%lld", &g);
	printf("Enter Server's private key(Xa): ");
	scanf("%lld",&xa);
	ya = modexp(g,xa,p);
	write(client, &p, sizeof(p));
	write(client, &g, sizeof(g));   
	write(client, &ya, sizeof(ya));

	long long yb;
	read(client, &yb, sizeof(yb));

	long long ka = modexp(yb,xa,p);
	printf("Shared secret key: %lld\n",ka);

	close(client);
	close(sock);
	return 0;
}
