#ifndef POHLIGH_H
#define POHLIGH_H
#include <stdlib.h>
#include<stdio.h>


typedef struct {
    int mod;
    
}groupe_t;


int F(int y,int g,int h,groupe_t G,int * aby);
int rhoP(groupe_t G,int g,int h);
int PohligH(groupe_t G,int g,int h,int B);
int factorasation(int* tab,int n,int B);

#endif