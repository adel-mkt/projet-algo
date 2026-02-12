/***************************************************/
/*                                                 */
/* adel.mokhtari@universite-paris-saclay.fr        */
/* abdelrahmen.bentahar@universite-paris-saclay.fr */
/*                                                 */
/***************************************************/


#include <stdio.h>
#include <stdlib.h>

/*************************************************/
/*                                               */
/*          definition type liste                */
/*                                               */
/*************************************************/

typedef struct Bloc
{
    int valeur ;
    struct Bloc * suite;
} Bloc;

typedef Bloc *Liste ;

/*************************************************/
/*                                               */
/*       definition type liste de listes         */
/*                                               */
/*************************************************/

typedef struct BlocListes
{
    Liste L;
    struct BlocListes *suivant;
} BlocListes;

typedef BlocListes *ListeDeListes;

/****************/

void depile(Liste *L)
{   Liste tmp = *L ;
    *L = (*L)->suite ;
    free(tmp) ;
}

/*******/

Liste ajoute(int x, Liste l)
{   Liste tmp = (Liste) malloc(sizeof(Bloc)) ;
    tmp->valeur = x ;
    tmp->suite = l ;
    return tmp ;
}

/*******/

Liste copieListe(Liste L)
{
    if (L == NULL) return NULL;
    Liste nouveau = malloc(sizeof(Bloc));
    nouveau->valeur = L->valeur;
    nouveau->suite = copieListe(L->suite);
    return nouveau;
}

/*******/

void empile(int x, Liste *L) 
{ *L = ajoute(x,*L) ; }

/*****************************/
/*                           */
/*       Affiche             */
/*                           */
/*****************************/

void affiche_rec(Liste l)
{
    if (l == NULL)
        printf("\n");
    else
    {
        printf("%d ", l->valeur);
        affiche_rec(l->suite);
    }
}


/*******/

void affiche_iter(Liste l)
{
    Liste L2 = l;
    while( L2 != NULL )
    {
        printf("%d", L2->valeur);
        if (L2->suite != NULL) printf(",");
        L2 = L2->suite;
    }
    // printf("\n");
}

void affiche_LDL(ListeDeListes LDL)
{
    printf("[");
    while (LDL != NULL) {
        printf(" [");
        affiche_iter(LDL->L);
        printf("] ");
        if (LDL->suivant != NULL) printf(",");
        LDL = LDL->suivant;
    }
    printf("]\n");
}

/****************************/
/*                          */
/*       Longueur           */
/*                          */
/****************************/

int longueur_rec (Liste l)
{
    if (l == NULL)
         return 0 ;
    else return (1 + longueur_rec(l->suite)) ;
}

/*******/

int longueur_iter (Liste l)
{
    Liste P = l;
    int cpt = 0 ;
    while (P != NULL)
    {   P = P->suite ;
        cpt++ ;
    }
    return cpt ;
}

/*************************************************/
/*                                               */
/*       Libere la memoire                       */
/*                                               */
/*************************************************/

void libererListe(Liste *L)
{
    while (*L != NULL){
        depile(L);
    }
      
}

void libererLDL(ListeDeListes *LDL)
{
    while (*LDL != NULL){
        ListeDeListes tmp = *LDL;
        libererListe(&((*LDL)->L));
        *LDL = (*LDL)->suivant;
        free(tmp);
    }
}

/***************************************************************/
/*                                                             */
/*       Ajoute une liste dans une liste de listes             */
/*                                                             */
/***************************************************************/

ListeDeListes ajoute_liste(Liste L, ListeDeListes LDL)
{
    ListeDeListes tmp = malloc(sizeof(BlocListes));
    tmp->L = L;
    tmp->suivant = LDL;
    return tmp;
}

/********************************************/
/*                                          */
/*       Ajoute en tete toute liste         */
/*                                          */
/********************************************/

ListeDeListes AETTL(int x, ListeDeListes LDL)
{
    if (LDL == NULL) return NULL;
    Liste copieL = copieListe(LDL->L);
    return ajoute_liste(ajoute(x, copieL), AETTL(x, LDL->suivant));
}

/****************************************************/
/*                                                  */
/*       Concatene deux listes de listes            */
/*                                                  */
/****************************************************/

ListeDeListes concat(ListeDeListes LDL1, ListeDeListes LDL2)
{
    if (LDL1 == NULL) return LDL2;
    ListeDeListes res = LDL1;
    while (res->suivant != NULL){
        res = res ->suivant;
    }
    res->suivant = LDL2;
    return LDL1;
}

/**********************************/
/*                                */
/*       Fonction PPQ             */
/*                                */
/**********************************/

ListeDeListes PPQ(int p1, int p2, int q)
{
    if (q == 0) return ajoute_liste(NULL, NULL);
    if (q < p1 || p2 < p1) return NULL;

    ListeDeListes res = NULL;

    for (int n = p1; n <= p2; n++){
        if (n > q) break;

        ListeDeListes sousListes = PPQ(p1, p2, q-n);
        if (sousListes != NULL){
            ListeDeListes ldl = AETTL(n, sousListes);
            res = concat(res, ldl);
            libererLDL(&sousListes);
        }
    }
    return res;
}

int main(){
    ListeDeListes ldl = PPQ(2,4,9);
    affiche_LDL(ldl);
    libererLDL(&ldl);
    return 0;
}