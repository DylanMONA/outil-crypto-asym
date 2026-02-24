#include "ST.h"

#include <stdio.h>





int long long exp_mod(int long long a,int long long n,int mod){// calcule a^n [mod]
    if(n==0){
        return 1;
    }
    if(n==1){
        return a;
    }
    int long long res=1;
    
    a=a%mod;
    while(n>0){
        if(n&0b1){
            res=res*a%mod;
        }
        a=a*a%mod;
        n=n>>1;
    }
    return res;
}


static void swap(int *a,int *b){
    int tmp;
    tmp=*a;
    *a=*b;
    *b=tmp;
}

int legendre(int a ,int b){// a/b

    if(a<0){
        a=a+b;
    }

    a=a%b;
    if(a==0){
        return 0;
    }
    if(a==1){
        return 1;
    }
    if(a==2){
        if((b&0b111)==0b001||(b&0b111)==0b111){
            return 1;
        }
        else return -1;
    }
    if(a==b-1){
        if((b&0b11)==0b01){
            return 1;
        }
        else return -1;
    }

    int res=1;
    while( a!=1 && a!=2 && a!= b-1 ){

        while( !(a&0b1)){
            
            a=a/2;
                if(!(a&0b1)){
                    a=a/2;
                }else{
                    if((a&0b111)==0b011 || (a&0b111)==0b101){
                        res=-res;
                    }
                }
    
        }
    
        if((a&0b11)==0b11 && (b&0b11)==0b11){
            res=-res;
        }
    
        swap(&a,&b);
        a=a%b;
        
    }
   
   
    if(a==1){
        return res;
    }
    if(a==2){
        if((b&0b111)==0b001||(b&0b111)==0b111){
            return res;
        }
        else return -res;
    }
    if(a==b-1){
        if((b&0b11)==0b01){
            return res;
        }
        else return -res;
    }
 
    return 2;
}

static int puis(int a,int mod){// 2^a [mod]
    if(a<0){
        return -1;
    }
    if(a==0){
        return 1;
    }
    if(a==1){
        return 2;
    }
    int res=2;
    for(int i=1;i<a;i++){
        res=res*2%mod;
    }
    
  
    return res;
}



static int inverse(int mod,int b){

    int a=mod;
    int u[2]={1,0};
    int v[2]={0,1};
    int tmp[2];
    b=b%mod;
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
    if(r>1){
        return -1;
    }

    if(v[1]<0){
        v[1]=v[1]+mod;
    }
    return v[1];
}



int shankT(int p, int a ,int n){


    int s=p-1;
    int alpha=0;
    while(!(s&0b1)){

        s=s/2;
        alpha++;
    }


    
    int b=exp_mod(n,s,p);//n^s [p]
    int r= exp_mod(a,(s+1)/2,p);// a^((s+1)/2) [p]
    int t=r*r*inverse(p,a);//r^2*a^-1 [p]

    int j=0;
    int tmp;
    for(int i=0;i<=alpha-2;i++){
        
        tmp=exp_mod(b,2*j,p);//b^(2j)  [p]

        tmp=tmp*t%p; //r^2*a^-1 *b^(2j)  [p]
   
        tmp=exp_mod(tmp,puis(alpha-2-i,p),p); //  (r^2*a^-1 *b^(2j))^2^(alpha-2-i)  [p]
       
        if(tmp==p-1){
            j=j+(1<<i);
            
        }
    }
    b=exp_mod(b,j,p)*r %p; // b^j [p]
    
    return b;
}