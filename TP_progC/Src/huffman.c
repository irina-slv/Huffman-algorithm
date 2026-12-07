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

void afficher_binaire_int(uint32_t n) {
    int nb_bits = sizeof(n) * 8;
    for (int i = nb_bits - 1; i >= 0; i--) {
        printf("%ld", (n >> i) & 1);
        if (i % 4 == 0 && i != 0) {
            printf(" "); // Espace tous les 4 bits pour la lecture
        }
    }
    printf("\n");
}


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

			if(feuille == NULL){printf ("Erreur malloc \r\n") ;return ;}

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

void afficherTabArbreHuffman(struct noeud* arbre[256], uint32_t taille){
	printf("\r\n=================================\r\n");
	printf("\r\n===== Tableau arbre Huffman =====\r\n");
	printf("\r\n=================================\r\n\n");
	for (uint32_t i =0 ; i<taille ;i++){
		printf("[%lu] c='%c' occ=%lu code=%lu taille=%lu G=%p D=%p\r\n\n",
				i,
				arbre[i]->c,
				arbre[i]->occurence,
				arbre[i]->code,
				arbre[i]->tailleCode,
				arbre[i]->gauche,
				arbre[i]->droite);


	}
	printf("\r\n=====  Fin Tableau arbre Huffman =====\r\n");
}

void triArbre(struct noeud* arbre[256], uint32_t taille){
	struct noeud* temp;

	for ( int i=0;i<taille-1;i++){
		for (int j=0 ; j<taille-1-i; j++){
			if (arbre[j]-> occurence > arbre[j+1]->occurence){
				temp=arbre[j];
				arbre[j]=arbre[j+1];
				arbre[j+1]=temp ;
			}
		}
	}
}

//Racine de l'arbe
struct noeud* racine = NULL;

void creerNoeud(struct noeud* arbre[256], uint32_t taille){
	while (taille>1){
		triArbre(arbre,taille);
		struct noeud* nouveau = malloc(sizeof(struct noeud));
		nouveau->c='!';
		nouveau -> occurence = arbre[0]->occurence+arbre[1]->occurence;
		nouveau -> code = 0;
		nouveau -> gauche = arbre[0];
		nouveau -> droite = arbre[1];
		arbre[0]=nouveau;
		arbre[1]= arbre[taille-1];
		taille--;
		afficherTabArbreHuffman(arbre,taille);

	}
	racine = arbre[0];
}

void parcourirArbre(struct noeud* ptrNoeud){
	if (ptrNoeud -> droite==NULL && ptrNoeud -> gauche==NULL){
		printf("Je suis une feuille '%c' (%lu) \r\n", ptrNoeud->c, ptrNoeud->occurence);
	}
	else{
		printf("Je suis un noeud (%lu) \r\n",ptrNoeud->occurence );
		parcourirArbre(ptrNoeud->droite);
		parcourirArbre(ptrNoeud->gauche);
	}

}

void creerCode(struct noeud* ptrNoeud,uint32_t code, uint32_t taille){
	if(ptrNoeud -> droite==NULL && ptrNoeud -> gauche==NULL){
	   ptrNoeud -> tailleCode=taille;
	   ptrNoeud ->code=afficher_binaire_int(ptrNoeud->code);
	   printf("%c \t code : %ld \t taille : %ld \r\n", ptrNoeud ->c, ptrNoeud->code, ptrNoeud->tailleCode);
	}
	else{
		creerCode (ptrNoeud -> droite, code<<1,taille+1);
		creerCode (ptrNoeud -> gauche, (code<<1)+1,taille+1);
	}
}
