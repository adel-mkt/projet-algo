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

typedef Bloc *Liste;
typedef Bloc *File ;

/***************************************/
/*                                     */
/*         Affichage de file           */
/*                                     */
/***************************************/

void affiche(File F)
{
    if (F==NULL){
        printf("[ ]\n");
    }
    else{
        printf("[ ");
        Liste premier = F->suite;
        Liste p = F->suite;
        while(premier!=NULL){
            printf("%d ", premier->valeur);
            premier = premier->suite;
            if(premier == p) break;
        }
        printf("]\n");
    }
}

/***************************************/
/*                                     */
/*          Entree de file             */
/*                                     */
/***************************************/

void entree(int x, File *F)
{
    Bloc *b = malloc(sizeof(Bloc));

    b->valeur = x;

    if (*F==NULL){
        b->suite = b;
        *F = b;
    }
    else {
        b->suite = (*F)->suite; // nouveau vers premier
        (*F)->suite = b; // ancien dernier vers nouveau
        *F = b; // entree vers nouveau
    }
}

/***************************************/
/*                                     */
/*          Sortie de file             */
/*                                     */
/***************************************/

void sortie(int *x, File *F){
    if (*F==NULL) return;

    Bloc *premier = (*F)->suite;
    *x = premier->valeur;

    if (premier == *F){
        *F = NULL;
    }
    else{
        (*F)->suite = premier->suite;
    }
    free(premier);
}

int main(){
    File F = NULL;
    int x;

    entree(23, &F);
    affiche(F);

    entree(17, &F);
    affiche(F);

    entree(93, &F);
    affiche(F);

    sortie(&x, &F);
    printf("sortie : %d\n", x);
    affiche(F);

    sortie(&x, &F);
    printf("sortie : %d\n", x);
    affiche(F);  

    sortie(&x, &F);
    printf("sortie : %d\n", x);
    affiche(F);
      
    return 0;
}