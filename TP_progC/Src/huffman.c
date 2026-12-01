#include <huffman.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define TAILLE_MAX_COMPRESS 500 // A modifier si besoin

//Texte non compressé
uint8_t texte[]="aaaabbbccd";


// Texte  compressé
uint8_t texteCompress[TAILLE_MAX_COMPRESS];

// Tableau du nombre d'occurence de chaque caractère
uint32_t tabCaractere[256]={0};

//Nombre de caractère total dans le texte non compressé
uint32_t nbrCaractereTotal = 0 ;

//Nombre de caractère différent dans le texte non compréssé
uint32_t nbrCaractereDifferent = 0 ;

//Arbre de Huffman
struct noeud* arbreHuffman[256];

void occurence(uint8_t* chaine, uint32_t tab[256]){
	int cpt =0 ;
	while (chaine[cpt] != '\0' ){
		tab[chaine[cpt]]++;
		cpt++;
	}
	nbrCaractereTotal = cpt ;
}

void creerFeuille(struct noeud* arbre[256],uint32_t tab[256]){
	uint32_t n = 0 ;
	for (uint32_t i=0; i<256;i++){
		if (tab[i] != 0){
			struct noeud* feuille = malloc(sizeof(struct noeud));

			if(feuille == NULL){printf ("Erreur malloc PD\n") ;return ;}

			feuille->c=(uint8_t)i;
			feuille->occurence=tab[i];
			feuille->code=0  ;
			feuille->tailleCode=0;
			feuille->gauche=NULL ;
			feuille->droite=NULL ;

			arbre[n]=feuille ;
			n++;
		}
	}
	nbrCaractereDifferent=n;
}
