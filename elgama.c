#include "elgama.h"
#include<stdlib.h>
#include<time.h>
#include <stdio.h>


static long long int expo_mod(int a, int b, int n) // a^b [n]
{
   
    if (b==0){
        return 1;
    }
    if(b==1){
        return a%n;
    }
    long long int res=1;
    int base=a %n;
    while(b!=0){
        if(b&0b1){
            res=res*base %n;
        }
        base=base*base%n;
        b=b>>1;
    }
    return res;

}

chif enc(cle_pb pk,long long int m){
    //choix du k
    int k;
    srand(time(NULL));
    k=rand()%(pk.Fq->mod-2)+2; // [2, p-1]
    long long int c1,c2;
    //calcul de s
    c2=m*expo_mod(pk.gpuisa,k,pk.Fq->mod);
    //calcul de r
    c1=expo_mod(pk.g,k,pk.Fq->mod);
    chif c;
    c.c1=c1;
    c.c2=c2;
    return c;
}

long long int dec(cle_pv sk,chif c,cle_pb pk){
    long long int m;
    m=c.c2*expo_mod(c.c1,pk.Fq->mod-1-sk.a,pk.Fq->mod)%pk.Fq->mod;
    return m;
}


static int eucl(int a,int  b){

    int pgcd;  
    
    //int q;
    int r=1;
    while(r!=0){
        
        //q=a/b;
        r=a%b;
        
        
        if(r!=0){
                       
            a=b;
            b=r;
            pgcd=a;
        }
        

    }
    
    return pgcd;
}


static int inverse(int c,int b){ // c = modulo ,b= le nombre qu'on cherche l'inverse

    int a=c;
    int u[2]={1,0};
    int v[2]={0,1};
    int tmp[2];
    b=b%c;
    int q,r=1;
    while(r!=0){
        q=a/b;
        r=a%b;
        if(r!=0){
            u[0]=u[0]-q*v[0];
            u[1]=u[1]-q*v[1];
            tmp[0]=u[0];
            tmp[1]=u[1];
            u[0]=v[0];
            u[1]=v[1];
            v[0]=tmp[0];
            v[1]=tmp[1];
            a=b;
            b=r;
        }
        

    }

    if(v[1]<0){
        v[1]=v[1]+c;
    }
    return v[1];
}

//mettre la fonction de hacher souhaiter
static long long int H(long long int m){

    return m;
}

sign signer(long long int m,cle_pb pk,cle_pv sk){
    long long int s;
    long long int r;
    do{
        int k;
        srand(time(NULL));
        do{
            k=rand()%(pk.Fq->mod-3)+2;

        }while(eucl(pk.Fq->mod-1,k)!=1);
        r =expo_mod(pk.g,k,pk.Fq->mod);
        
        s=(H(m)-r*sk.a)*inverse(pk.Fq->mod-1,k)%(pk.Fq->mod-1);

        if(s<0){
            s=s+pk.Fq->mod - 1;
        }

    }while(s==0);
    
    sign sig;
    sig.r=r;
    sig.s=s;

    return sig;
}

int ver(long long int m,sign sig,cle_pb pk){

    if (!((sig.r<pk.Fq->mod)&& (sig.r>0)&&(sig.s<pk.Fq->mod-1)&&(sig.s>0))){
        return 0;
    }
    int gau;
    int dro;
    gau=expo_mod(pk.g,H(m),pk.Fq->mod);
    dro=(expo_mod(pk.gpuisa,sig.r,pk.Fq->mod)*expo_mod(sig.r,sig.s,pk.Fq->mod))%pk.Fq->mod;
    if(gau==dro){
        return 1;
    }
    return 0;
}