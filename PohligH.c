#include <stdlib.h>
#include<stdio.h>
#include"PohligH.h"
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






int factorasation(int* tab,int n,int B){
    //initialisation du tab
    for (int i = 0; i <= B; i++)
        tab[i] = 0;
    //factorisation
    for(int i=2;i<=B&&n!=1;i++){
        while((n%i)==0){
            tab[i]++;
            
            n=n/i;
            
        }
    }
    if(n==1){
        return 1;//reussi
    }
    return 0;//rater il y a un facteur plus grand que B
}



int PohligH(groupe_t G,int g,int h,int B){
    //tab pour stocker les facteur premier et leur puissance
    int tab[B+1];
    factorasation(tab,G.mod-1,B);
    int res=0;
    int ni,gi,hi,xi;
    //pour chaque facteur premier
    for (int i=2;i<=B;i++){
        if(tab[i]>0){
            //printf(" i : %d  puissance : %d \n",i,tab[i]);
            ni=(G.mod-1)/expo_mod(i,tab[i],G.mod-1);
            //printf(" ni : %d  \n",ni);
            gi=expo_mod(g,ni,G.mod);
            //printf(" gi : %d  \n",gi);
            hi=expo_mod(h,ni,G.mod);
            //printf(" hi : %d  \n",hi);
            xi= BSGS(G,gi,hi);
            //printf(" xi : %d  \n",xi);
            
            //reste chinoise
            res=(res+xi*ni*inverse(expo_mod(i,tab[i],G.mod-1),ni))%(G.mod-1);

        }
    }
    return res;
}


int main(){
    
    int h;
    int g;
    groupe_t F;


    h=153;
    g=2;
    F.mod=181;
   
    int res =PohligH(F,g,h,10);
    printf("%d\n",res);
    // Verification
    int test;

    test=expo_mod(2,res,F.mod);
    printf(" test  %d\n",test);
    return 0;
}
