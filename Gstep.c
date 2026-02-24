#include <stdlib.h>
#include<stdio.h>
#include <math.h>

#include"Gstep.h"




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

static  int expo_mod(int a, int b, int n) // a^b [n]
{
   
    if (b==0){
        return 1;
    }
    if(b==1){
        return a%n;
    }
     int res=1;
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



int BSGS(groupe_t G,int g,int h){   
    int t;
    t=(int)(sqrt(G.mod-1))+1;
    int tab[t];
    int gt=1;
    // baby step
    for(int i=0;i<t;i++){ //methode naif je n'avais pas d'idee intelligent cela serai quoi ici par exemple
        tab[i]=gt;
        gt=(gt*g)%G.mod;
    }
    
    

    int gt_inv=inverse(G.mod,gt);

   
    int membreG = h %G.mod;
    // giant step
    for(int q=0;q<(G.mod/t);q++){
        for(int i=0;i<t;i++){
            if(tab[i]==membreG){
                return q*t+i;
            }
        }
        membreG=(membreG*gt_inv)%G.mod;
    }   
    return -1; // pas trouve
    
  
    

}




int main(){
    
    int h;
    int g;
    groupe_t F;


    h=57;
    g=3;
    F.mod=113;
   
    int res =BSGS(F,g,h);
    printf("%d\n",res);
    // Verification
     int test;

    test=expo_mod(3,res,F.mod);
    printf(" test  %d\n",test);
    return 0;
}
