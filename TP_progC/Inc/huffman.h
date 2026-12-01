

#include <stdint.h>

void occurence(uint8_t* chaine, uint32_t tab[256]);

#define TAILLE_MAX_COMPRESS 500 // A modifier si besoin

//Texte non compressé
extern uint8_t texte[];

// Texte  compressé
extern uint8_t texteCompress[TAILLE_MAX_COMPRESS];

// Tableau du nombre d'occurence de chaque caractère
extern uint32_t tabCaractere[256];

//Nombre de caractère total dans le texte non compressé
extern uint32_t nbrCaractereTotal;

//Nombre de caractère différent dans le texte non compréssé
extern uint32_t nbrCaractereDifferent;

//Arbre de Huffman
extern struct noeud* arbreHuffman[256];
