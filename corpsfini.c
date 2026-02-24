#include<stdlib.h>
#include <string.h>
#include <stdio.h>
#include"corpsfini.h"


void freeP(pol_t* a){
    free(a->corps);
    free(a->poly);
    a->degre=0;
    free(a);
}

pol_t* initP(int *pol, const size_t taille, corps_t* crp){
    
    pol_t* res;
    res=malloc(sizeof(*res));
    res->poly=malloc(taille*sizeof(*pol));
    res->poly=pol;
    res->degre=taille-1;
    res->corps=malloc(sizeof(*crp));
    res->corps=crp;

    return res;
}


pol_t* initPnul(size_t t, corps_t* crp){

    pol_t* res;
    res=malloc(sizeof(*res));
    res->poly=malloc(t*sizeof(*res->poly));
    memset(res->poly,0,t*sizeof(*res->poly));
    res->degre=t-1;
    res->corps=malloc(sizeof(*crp));
    res->corps=crp;
    return res;

}

static int check(pol_t *a, pol_t* b){

    if(a->corps->mod==b->corps->mod){
        return 1;
    }
    return 0;
}

void affP(pol_t *a){

    for(int i=0;i<a->degre+1;i++){
        if(a->poly[i]==0){
            continue;
        }
        
        if(i>1){
            fprintf(stdout," %uX^%d",a->poly[i],i);
        }
        if(i==1){
            fprintf(stdout," %uX",a->poly[i]);
        }
        if(i==0){
            fprintf(stdout," %u",a->poly[i]);
        }

        if(a->poly[i]!=0&&i+1!=a->degre+1){

            if(a->poly[i+1]!=0)
                fprintf(stdout,"+");
        }
    }
    fprintf(stdout,"\n");
}


pol_t* multiP(pol_t *a,pol_t *b){

    pol_t *res;
    if(!check(a,b)){//verif si mod et car sont les meme
        fprintf(stderr,"pas dans le meme ensemble");
        return NULL;
    }
   

    size_t t1 =a->degre;
    size_t t2 =b->degre;
    res=initPnul(t1+t2+1,a->corps);
   
    for(int i=0;i<t1+1;i++){
        for(int j=0 ;j<t2+1;j++)
            res->poly[i+j]=(res->poly[i+j]+a->poly[i]*b->poly[j])%a->corps->mod;
    }
    





    return res;
}

static pol_t* soustration(pol_t*a,pol_t* b){

    int t;
    int min;
    int flag=0;
    if(a->degre>b->degre){
        t=a->degre;
        min=b->degre;
        flag=1;
    }else{
        t=b->degre;
        min=a->degre;
    }
    pol_t*res;
    
    res=initPnul(t+1,a->corps);
    for(int i=0;i<min+1;i++)
        res->poly[i]=(a->poly[i]-b->poly[i]+a->corps->mod)%a->corps->mod;
    for(int i=min+1;i<t+1;i++){
        if(flag){
            res->poly[i]=(a->poly[i]+a->corps->mod)%a->corps->mod;
        }else{
            res->poly[i]=(-b->poly[i]+a->corps->mod)%a->corps->mod;
        }
    }
    return res;
}

static void swap(pol_t**a,pol_t**b){

    pol_t* tmp;
    tmp=initPnul((*a)->degre+1,(*a)->corps);
    for(int i=0;i<(*a)->degre+1;i++){
        tmp->poly[i]=(*a)->poly[i];
    }
    *a=initPnul((*b)->degre+1,(*a)->corps);
    for(int i=0;i<(*b)->degre+1;i++){
        (*a)->poly[i]=(*b)->poly[i];
    }
    *b=initPnul(tmp->degre+1,(*a)->corps);
    for(int i=0;i<tmp->degre+1;i++){
        (*b)->poly[i]=tmp->poly[i];
    }

}

static int Pnul(pol_t *a){

    for(int i=0;i<a->degre+1;i++){
        if(a->poly[i]!=0){
            return 1;
        }
    }
    return 0;
}

pol_t* eucl(pol_t* a,pol_t* b,pol_t** u,pol_t**v){

    pol_t* pgcd;
    int un[1]={1};
    pol_t *z[2];
    z[0]=initP(un,1,a->corps);
    z[1]=initPnul(1,a->corps);
    pol_t *y[2];
    y[1]=initP(un,1,a->corps);
    y[0]=initPnul(1,a->corps);
    
    
    pol_t* q;
    pol_t* r;
    while(Pnul(r)!=0){
        fprintf(stdout,"ivi\n");
        divP(a,b,&q,&r);
        
        if(Pnul(r)!=0){
            z[0]=soustration(z[0],multiP(q,y[0]));
            z[1]=soustration(z[1],multiP(q,y[1]));

            swap(&z[0],&y[0]);
            swap(&z[1],&y[1]);
            
            a=initP(b->poly,b->degre+1,a->corps);
            b=initP(r->poly,r->degre+1,a->corps);
            pgcd=initP(q->poly,q->degre+1,a->corps);
        }
        

    }
    *u=initP(y[0]->poly,y[0]->degre+1,y[0]->corps);
    *v=initP(y[1]->poly,y[1]->degre+1,y[0]->corps);
    return pgcd;
}


int inverse(corps_t* c,int b){

    int a=c->mod;
    int u[2]={1,0};
    int v[2]={0,1};
    int tmp[2];
    b=b%c->mod;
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
        v[1]=v[1]+c->mod;
    }
    return v[1];
}

static uint32_t verifD(pol_t*a){
    int i=a->degre;
    while(a->poly[i]==0&&i>0){
        a->degre--;
        i--;
    }
    return a->degre;
}

void divP(pol_t *a,pol_t *b,pol_t** q,pol_t** r){

    
    if(!check(a,b)){//verif si mod et car sont les meme
        fprintf(stderr,"pas dans le meme ensemble");
        return;
    }
    
    size_t t1 =a->degre;
    size_t t2 =b->degre;
    if(t1<t2){
        fprintf(stdout,"le 1er pol doit etre de plus grand degre");
        return;
    }

    
    *q=initPnul(a->degre-b->degre+1,a->corps);
    *r=initPnul(b->degre,a->corps);
    pol_t *res;
    pol_t *sous;
    res=initP(a->poly,t1+1,a->corps);

    int inv;
    int *pol;
    
    
    
        while(res->degre>=b->degre){
            pol=malloc((res->degre-b->degre+1)*(sizeof(*pol)));
            memset(pol,0,sizeof(*pol));
            inv=inverse(a->corps,b->poly[b->degre]);
            //fprintf(stdout,"%d",inv);
            pol[res->degre-b->degre]=(inv*res->poly[res->degre])%a->corps->mod;
            (*q)->poly[res->degre-b->degre]=(inv*res->poly[res->degre])%a->corps->mod;
            
            sous=initP(pol,res->degre-b->degre+1,a->corps);
            //fprintf(stdout,"reste \n");
            //affP(sous);
            sous=multiP(sous,b);
            //fprintf(stdout,"la soustra \n");
            //affP(sous);
            for(int i=0;i<res->degre+1;i++){

                res->poly[i]=(res->poly[i]-sous->poly[i]+a->corps->mod) %a->corps->mod;
              //  fprintf(stdout,"nouveau A \n");
                //affP(res);
            }
            
            res->degre=verifD(res);
           // fprintf(stdout,"nouveau A \n");
            //affP(res);
            
            free(pol);
            
        }

    *r=initP(res->poly,res->degre+1,res->corps);
    fprintf(stdout,"quotient et reste\n");
    affP(*q);
    affP(*r);
    
}

static pol_t* initPFQ(corps_t *a){
    pol_t* P;
    int* pol=malloc(a->n*sizeof(*pol)+1);
    pol[1]=a->mod-1;
    pol[a->n]=1;
    P=initP(pol,a->n+1,a);
    return P;

}

pol_t* multiPq(pol_t *a,pol_t *b){

    pol_t*q;
    pol_t*r;
    pol_t* mul;
    mul=multiP(a,b);
    pol_t* P;
    P=initPFQ(a->corps);
    if(mul->degre>P->degre)
        divP(mul,P,&q,&r);
    
    return r;
}

pol_t* inverseFq(corps_t* a,pol_t *b){

    pol_t *u;
    pol_t* v;
    pol_t* P;
    P=initPFQ(a);
    eucl(b,P,&u,&v);


    return u;
}


