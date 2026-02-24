#include <stdlib.h>
#include<stdio.h>
#include"roh_polard.h"

//gcc -Wall roh_polard.c -o roh_pol
//  ./roh_pol

int F(int y,int g,int h,groupe_t G,int * aby){
    //1mod 3
    if((y%3)==1){
        y=h*y % (G.mod);
        aby[0]++;
        aby[0]=aby[0]%(G.mod-1);
        return y;

    }
    
    //2 mod 3
    if((y%3)==2){
        y=g*y %(G.mod);
        aby[1]++;
        aby[1]=aby[1]%(G.mod-1);
        return y;
    }
    //0mod 3
    if((y%3)==0){
        y=y*y% (G.mod);
        aby[0]=2*aby[0]%(G.mod-1);
        aby[1]=2*aby[1]%(G.mod-1);
        return y;
    }





    return 0;
}


static int inverse(int c,int b){ // c = modulo b= le nombre qu'on cherche l'inverse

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



int rhoP(groupe_t G,int g,int h){
    int y;
    y=1;
    int y2=y;
    int index=0;
    //a et b pour y
    int aby [2] ={0,0};
    //a et b pour y2
    int aby2 [2]={0,0};
    //recherche une colision
    do{
        index++;
        y=F(y,g,h,G,aby);
        y2=F(F(y2,g,h,G,aby2),g,h,G,aby2);
        //voir l'evolution des a et b
        // printf("%d  : y =  %d  , y2 =  %d \n",index,y,y2);
        // printf("h  %d g %d    h : %d   g: %d  \n",aby[0],aby[1],aby2[0],aby2[1]);
    }while(y2!=y);
    //retrouver notre x
    int inversedesB=inverse(G.mod-1,aby[0]-aby2[0]+G.mod-1);
    int x;
    int a=aby2[1]-aby[1];
    if(a<0){
        a=a+(G.mod-1);
    }
    x=(a*inversedesB) %(G.mod-1);

    return x ;
    

}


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


int main(){
    
    int h;
    int g;
    groupe_t F;


    h=229;
    g=2;
    F.mod=383;
   
    int res =rhoP(F,g,h);
    printf("%d\n",res);
    // Verification
    long long int test;

    test=expo_mod(2,res,F.mod);
    printf(" test  %lld\n",test);
    return 0;
}
