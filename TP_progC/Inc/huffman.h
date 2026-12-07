
#include <stdio.h>
#include <stdint.h>

struct noeud{
	uint8_t c;            //Caractère intial
	uint32_t occurence;   //Nombre d'occurences
	uint32_t code ;		  //Code binaire dans l'arbre
	uint32_t tailleCode;  //Nombre de bits du code
	struct noeud *gauche, *droite ; //Lien vers les noeuds suivants
};

void occurence(uint8_t* chaine, uint32_t tab[256]);
void creerFeuille(struct noeud* arbre[256],uint32_t tab[256]);
void afficherTabArbreHuffman(struct noeud* arbre[256], uint32_t taille);
void creerFeuille(struct noeud* arbre[256],uint32_t tab[256]);
void triArbre(struct noeud* arbre[256], uint32_t taille);
void creerNoeud(struct noeud* arbre[256], uint32_t taille);
void parcourirArbre(struct noeud* ptrNoeud);
void creerCode(struct noeud* ptrNoeud,uint32_t code, uint32_t taille);
void afficher_binaire_int(uint32_t code,uint32_t taille);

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

extern struct noeud* racine;


