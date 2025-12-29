#include<stdio.h>
#include<unistd.h>
#include<arpa/inet.h>

long long modexp(long long b, long long e, long long m){
	long long r = 1;
	while(e){
		if(e & 1) r = (r*b) % m;
		b= (b*b) % m;
		e>>=1;
	}
	return r;
}

int main(){
	int sock = socket(AF_INET,SOCK_STREAM,0);
	struct sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(8080);
	addr.sin_addr.s_addr = inet_addr("127.0.0.1");

	connect(sock, (struct sockaddr*)&addr, sizeof(addr));

	long long p,g,ya,yb,xb;
	read(sock,&p,sizeof(p));
	read(sock,&g,sizeof(g));
	read(sock,&ya,sizeof(ya));
	printf("Enter Client's private key(Xb): ");
	scanf("%lld",&xb);
	yb = modexp(g,xb,p);
	
	write(sock,&yb,sizeof(yb));

	long long Kb = modexp(ya,xb,p);
	printf("Shared Secret is: %lld\n", Kb);
	close(sock);
	return 0;
}
	
