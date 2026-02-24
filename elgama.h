#ifndef ELGAMA_H
#define ELGAMA_H

typedef struct {
    int mod;
    int n;//p^n
}corps_t;


typedef struct {
	int a;
	
}cle_pv;




typedef struct {
	corps_t *Fq; 
	
	int g;
	int gpuisa; // g^a
}cle_pb;


typedef struct {
	
	long long int c1;
	long long int c2;
}chif;

typedef struct {
	
	long long int r;
	long long int s;
}sign;

chif enc(cle_pb pk,long long int m);
long long int dec(cle_pv sk,chif c,cle_pb pk);
sign signer(long long int m,cle_pb pk,cle_pv sk);
int ver(long long int m,sign sig,cle_pb pk);





#endif
