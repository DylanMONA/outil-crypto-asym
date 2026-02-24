#ifndef CORPSFINI_H
#define CORPSFINI_H
#include <inttypes.h>
#include <sys/types.h>

#define DERGREMAX 31

typedef struct {
    uint32_t mod;
    uint32_t n;//p^n
}corps_t;

typedef struct pol{
    int *poly; 
    corps_t *corps;
    uint32_t degre;
}pol_t;


pol_t* multiP(pol_t *a,pol_t *b);
void divP(pol_t *a,pol_t *b,pol_t** q,pol_t** r);

pol_t* initPnul(size_t t, corps_t* crp);

int inverse(corps_t* a,int b);
pol_t* eucl(pol_t* a,pol_t* b,pol_t** u,pol_t**v);
void affP(pol_t *a);
pol_t* initP(int *pol, const size_t taille, corps_t* crp);
void freeP(pol_t* a);

pol_t* multiPq(pol_t *a,pol_t *b);

pol_t* inverseFq(corps_t* a,pol_t *b);

#endif 
