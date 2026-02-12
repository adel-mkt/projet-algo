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
/*                type bool�en                   */
/*                                               */
/*************************************************/

typedef enum {false, true} bool;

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
/*                briques de base                */
/*                                               */
/*************************************************/


/*** les 5 fonctionnalit�s suivantes sont plus du sucre syntaxique que du code utile  ***/
/*** sauf � vouloir pouvoir basculer � moindre frais sur une impl�menation des listes ***/
/**** diff�rentes des listes chain�es propos�es dans le cadre de ce projet            ***/

// Liste Vide() { return NULL ; }
// void initVide(Liste *L) { *L = NULL ; }
// bool estVide(Liste l) { return l == NULL ; }
// int premier(Liste l) { return l->valeur ; }
// Liste suite(Liste l) { return l->suite ; }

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
        printf("%d ", L2->valeur);
        L2 = L2->suite;
    }
    printf("\n");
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

/*****************************************/
/*                                       */
/*                 VireDernier           */
/*     avec un depile                    */
/* � la main opportuniste (version iter) */
/* ou en utilisant depile (version rec ) */ 
/*                                       */
/*****************************************/

void VD (Liste *L)
          // *L non NULL ie liste non vide
{
     if ( (*L)->suite == NULL )
            depile(L) ;   // moralement : depile(& (*L)) ;
     else VD (& (*L)->suite) ;
}

void VireDernier_rec (Liste *L)
{
     if ( *L != NULL )
          VD(L);        // moralement : VD(& (*L)) ;
}

/*************/

void VireDernier_iter (Liste *L)
{
    if ( *L != NULL)
    {
        while ( (*L)->suite != NULL )
                 L = & (*L)->suite  ;   //  &  (**L).suite  ;
        free(*L) ;
        *L = NULL ;
     }
}


/*************************************************/
/*                                               */
/*       Libere la memoire                       */
/*                                               */
/*************************************************/

void VideListe(Liste *L)
{
    if ( *L != NULL )
    {
        depile(L);
        VideListe(L);
    }
      
}

/********************************************/
/*                                          */
/*          UnPlusDeuxgalTrois              */
/*                                          */
/********************************************/

// Renvoie si le 3eme element est egale la somme du premier et du second
bool UnPlusDeuxEgalTrois (Liste L)
{ 
    int a = 0;
    int b = 0;
    int c = 0;

    if (L == NULL || L->suite == NULL || L->suite->suite == NULL){
        return false;
    }
    a = L->valeur;
    b = L->suite->valeur;
    c = L->suite->suite->valeur;

    return (c == a + b);
}
   
/********************************************/
/*                                          */
/*             PlusCourte                   */
/*                                          */
/********************************************/

// Renvoie vrai si L1 est strictement plus courte que L2 (version récursive)
bool PlusCourteRec (Liste L1, Liste L2)
{
    if (L1 == NULL) return (L2 != NULL);
    if (L2 == NULL) return false;
    else return PlusCourteRec(L1->suite, L2->suite);
}

/*******/

// Renvoie vrai si L1 est strictement plus courte que L2 (version itérative)
bool PlusCourteIter (Liste L1, Liste L2)
{
    while (L1 != NULL && L2 != NULL){
        L1 = L1->suite;
        L2 = L2->suite;
    }
    return (L1 == NULL && L2 != NULL);
}
   
  
/********************************************/
/*                                          */
/*              Verifiek0                   */
/*                                          */
/********************************************/

// Renvoie vrai si la liste contient exactement k occurences de 0 (version récursive)
bool VerifiekORec (Liste L, int k)
{
    if (k < 0) return false;
    if (L == NULL) return k == 0;
    if (L->valeur == 0) return VerifiekORec(L->suite, k-1);
    else return VerifiekORec(L->suite, k);
}
   
/*******/

// Renvoie vrai si la liste contient exactement k occurences de 0 (version itérative)
bool VerifiekOIter (Liste L, int k)
{
    int cpt = 0;
    while (L != NULL && cpt <= k){
        if (L->valeur == 0) cpt++;
        L = L->suite;
    }
    return cpt == k;
}
   

/********************************************/
/*                                          */
/*     NombreTermesAvantZero                */
/*                                          */
/********************************************/

// Renvoie le nombre de termes avant la premiere occurence de 0 (version itérative)
int NTAZ_It (Liste L)
{
    int cpt = 0;
    while (L != NULL && L->valeur != 0){
        cpt++;
        L = L->suite;
    }
    return cpt;
}

/*******/

// Renvoie le nombre de termes avant la premiere occurence de 0 (version recursive
// sans sous-fonctionnalité et non terminale)
int NTAZ_Rec (Liste L)
{
    if (L == NULL || L->valeur == 0) return 0;
    else return 1 + NTAZ_Rec(L->suite);
}

/*******/

// sous-fonction de NTAZ_RTSF
int NTAZ_RTSF_aux(Liste L, int cpt)
{
    if (L == NULL || L->valeur == 0) return cpt;
    else return NTAZ_RTSF_aux(L->suite, cpt + 1);

}

// Renvoie le nombre de termes avant la premiere occurence de 0 (version recursive
// terminale avec une sous-fonction)
int NTAZ_RTSF (Liste L)
{   
    return NTAZ_RTSF_aux(L, 0);
}

/*******/

// sous-procedure de NTAZ_RTSP
void NTAZ_RTSP_aux(Liste L, int *cpt)
{
    if (L == NULL || L->valeur == 0) return;
    else {
        (*cpt)++;
        NTAZ_RTSP_aux(L->suite, cpt);
    }
}

// Renvoie le nombre de termes avant la premiere occurence de 0 (version recursive
// terminale avec une sous-procedure)
int NTAZ_RTSP (Liste L)
{
    int cpt = 0;
    NTAZ_RTSP_aux(L, &cpt);
    return cpt;
}


/********************************************/
/*                                          */
/*              TuePos                      */
/*                                          */
/********************************************/

// sous-procédure de TuePosRec
void TuePosRec_aux(Liste *L, int pos)
{
    if (*L == NULL) return;
    if ((*L)->valeur == pos){
        Liste tmp = *L;
        *L = (*L)->suite;
        free(tmp);
        TuePosRec_aux(L, pos+1);
    }
    else {
        TuePosRec_aux(&((*L)->suite), pos+1);
    }
}

// Supprime recursivement les elements dont la valeur est egale à 
// leur position initiale dans la liste
void TuePosRec (Liste * L)
{
    TuePosRec_aux(L, 1);
}

/*******/

// Supprime iterativement les elements dont la valeur est egale à 
// leur position initiale dans la liste
void TuePosIt (Liste * L)
{
    int pos = 1;
    while(*L != NULL){
        if ((*L)->valeur == pos){
            Liste tmp = *L; 
            *L = (*L)->suite;
            free(tmp);
            pos++;
        }
        else {
        L = &((*L)->suite);
        pos++;
        }
    }
}

/********************************************/
/*                                          */
/*            TueRetroPos                   */
/*                                          */
/********************************************/

// sous-procédure de TueRetroPos
void TueRetroPos_aux(Liste *L, int *pos)
{
    if ((*L) == NULL) return;

    TueRetroPos_aux(&((*L)->suite), pos);
    (*pos)++;

    if ((*L)->valeur == *pos){
        Liste tmp = *L;
        *L = (*L)->suite;
        free(tmp);
    }
}

// Supprime recursivement les elements dont la valeur est egale à 
// leur position en partant de la fin de la liste
void TueRetroPos (Liste * L)
{
    int pos = 0;
    TueRetroPos_aux(L, &pos);
}

/*************************************************/
/*                                               */
/*           Main                                */
/*                                               */
/*************************************************/


// int main(int argc, char** argv)

int main()
{
    Liste l ;

        l = NULL ;
        VireDernier_rec  (&l) ;
        VireDernier_iter (&l) ;
        affiche_rec(l) ; 
        affiche_iter(l) ; 
        printf(" %d \n", longueur_iter(l)) ; 
        printf(" %d \n", longueur_rec(l)) ; 
        VideListe(&l);
        return 0;
}