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
/*          definition type bloc_image           */
/*                                               */
/*************************************************/

typedef struct bloc_image{ 
    bool blanc;
    struct bloc_image * Im[4];
} bloc_image;

typedef bloc_image *image ;

/*************************************************/
/*                                               */
/*          Fonction à écrire                    */
/*                                               */
/*************************************************/

/****************************************/
/*                                      */
/*           FreeImg                    */
/*                                      */
/****************************************/

// Libère recursivement une image (quadtree)
void FreeImg(image img) {
    if (img == NULL) return;

    if (!img->blanc) {
        for (int i = 0; i < 4; i++) {
            FreeImg(img->Im[i]);
        }
    }
    free(img);
}

/*********************************/
/*                               */
/*          Wht                  */
/*                               */
/*********************************/

// Crée et renvoie une image blanche
image Wht(){
    image img = malloc(sizeof(bloc_image));
    if(img == NULL) return NULL;

    img->blanc = true;
    for(int i = 0; i < 4; i++) img->Im[i] = NULL;

    return img;
}

/*********************************/
/*                               */
/*          Blk                  */
/*                               */
/*********************************/

// Crée et renvoie une image noire
image Blk(){
    return NULL;
}

/*********************************/
/*                               */
/*          Cut                  */
/*                               */
/*********************************/

// Crée et renvoie une image composée de 4 sous-images
image Cut(image i0, image i1, image i2, image i3){
    image img = malloc(sizeof(bloc_image));
    if(img == NULL) return NULL;

    img->blanc = false;
    img->Im[0] = i0;
    img->Im[1] = i1;
    img->Im[2] = i2;
    img->Im[3] = i3;

    return img;
}

/*************************************/
/*                                   */
/*          Affiche                  */
/*                                   */
/*************************************/

// Affiche une image
void Affiche(image img){
    if(img == NULL) printf("Z");
    else if (img->blanc) printf("o");
    else{
        printf("*");
        for(int i = 0; i < 4; i++) Affiche(img->Im[i]);
    }
}

/*****************************************/
/*                                       */
/*          ProfAffiche                  */
/*                                       */
/*****************************************/

// Affiche une image avec sa profondeur
void ProfAffiche(image img, int p){
    if(img == NULL) printf("Z%d", p);
    else if (img->blanc) printf("o%d", p);
    else{
        printf("*%d", p);
        for (int i = 0; i < 4; i++) {
            ProfAffiche(img->Im[i], p + 1);
        }
    }
}

/*************************************/
/*                                   */
/*          Lecture                  */
/*                                   */
/*************************************/

// Lit depuis l'entrée et crée une image
image Lecture(){
    int c = 0;
    do{
        c = getchar();
        if (c == EOF) return NULL;
    }while(c != 'Z' && c != 'o' && c != '*');

    if(c == 'Z') return Blk();
    else if(c == 'o') return Wht();
    else {
        image i0 = Lecture();
        image i1 = Lecture();
        image i2 = Lecture();
        image i3 = Lecture();
        return Cut(i0, i1, i2, i3);
    }
}

/****************************************/
/*                                      */
/*          DessinNoir                  */
/*                                      */
/****************************************/

// Teste si l'image est entièrement noire
bool DessinNoir(image img){
    if(img == NULL) return true;
    if (img->blanc) return false;
    return DessinNoir(img->Im[0]) && DessinNoir(img->Im[1]) && DessinNoir(img->Im[2]) && DessinNoir(img->Im[3]);
}

/*****************************************/
/*                                       */
/*          DessinBlanc                  */
/*                                       */
/*****************************************/

// Teste si l'image est entièrement blanche
bool DessinBlanc(image img){
    if(img == NULL) return false;
    if (img->blanc) return true;
    return DessinBlanc(img->Im[0]) && DessinBlanc(img->Im[1]) && DessinBlanc(img->Im[2]) && DessinBlanc(img->Im[3]);
}

/*****************************************/
/*                                       */
/*          QuotaNoir                    */
/*                                       */
/*****************************************/

// Renvoie la proportion de noir dans une image
double QuotaNoir(image img){
    if(img == NULL) return 1.;
    if(img->blanc) return 0.;
    double acc = 0.;
    for(int i = 0; i < 4; i++) acc += QuotaNoir(img->Im[i]);
    return acc / 4.;
}

/*************************************/
/*                                   */
/*          Copie                    */
/*                                   */
/*************************************/

// Crée une copie d'une image
image Copie(image img){
    if (img == NULL) return Blk();
    if (img->blanc) return Wht();

    image ci0 = Copie(img->Im[0]);
    image ci1 = Copie(img->Im[1]);
    image ci2 = Copie(img->Im[2]);
    image ci3 = Copie(img->Im[3]);

    return Cut(ci0, ci1, ci2, ci3);
}

/*****************************************/
/*                                       */
/*          Diagonale                    */
/*                                       */
/*****************************************/

// Renvoie une image contentant une diagonale noire
// de profondeur p
image Diagonale(int p){
    if(p == 0) return Blk();
    else return Cut(Diagonale(p-1), Wht(), Wht(), Diagonale(p-1));
}

/**********************************************/
/*                                            */
/*          SimplifieProfP                    */
/*                                            */
/**********************************************/

// Simplifie une image à partir de la profondeur p en 
// fusionnant les zones uniformes
void SimplifieProfP(image *img, int p){
    if (*img == NULL) return;
    if(p <= 0){
        if(DessinBlanc(*img)){
            FreeImg(*img);
            *img = Wht();
            return;
        }
        if(DessinNoir(*img)){
            FreeImg(*img);
            *img = NULL;
            return;
        }
    }else if (!(*img)->blanc){
        for (int i = 0; i < 4; i++){
            SimplifieProfP(&((*img)->Im[i]), p-1);
        }
    }
}

/*****************************************/
/*                                       */
/*          Incluse                      */
/*                                       */
/*****************************************/

// Teste si l'image img1 est incluse dans l'image img2
bool Incluse(image img1, image img2){
    if (img1 == NULL) return (img2 == NULL);
    if (img1->blanc) return true;
    if (img2 == NULL) return true;
    if (img2->blanc) return false;
    return Incluse(img1->Im[0], img2->Im[0]) &&
           Incluse(img1->Im[1], img2->Im[1]) &&
           Incluse(img1->Im[2], img2->Im[2]) &&
           Incluse(img1->Im[3], img2->Im[3]);
}

/***************************************************/
/*                                                 */
/*          CompteSousImagesGrises                 */
/*                                                 */
/***************************************************/

// Renvoie le nombre d'images grises, avec un quota noir
// compris entre 1/3 et 2/3
int CompteSousImagesGrises(image img){
    if (img == NULL) return 0;
    if(DessinBlanc(img) || DessinNoir(img)) return 0;
    else{
        double quotaNoir = QuotaNoir(img);
        int cpt = 0;
        if(quotaNoir >= 1.0/3.0 && quotaNoir <= 2.0/3.0) cpt++;
        return cpt 
            + CompteSousImagesGrises(img->Im[0]) 
            + CompteSousImagesGrises(img->Im[1]) 
            + CompteSousImagesGrises(img->Im[2]) 
            + CompteSousImagesGrises(img->Im[3]);
    }
}

/********************************************/
/*                                          */
/*          Labyrinthe                      */
/*                                          */
/********************************************/

// Teste s'il existe un chemin possible dans l'image
bool Labyrinthe(image img){
    if(DessinNoir(img)) return false;
    else if(DessinBlanc(img)) return true;
    else 
        return Labyrinthe(img->Im[0]) || Labyrinthe(img->Im[1]) || Labyrinthe(img->Im[2]) || Labyrinthe(img->Im[3]);
}

int main(){
    Affiche(Diagonale(3));
    return 0;
} 