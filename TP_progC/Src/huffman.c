#include <huffman.h>
#include <stdint.h>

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
