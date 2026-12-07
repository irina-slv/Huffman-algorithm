#include <stdint.h>
#include <stm32f446xx.h>
#include <stdio.h>
#include "main.h"
#include "gpio.h"
#include "usart.h"
#include "timer.h"
#include "util.h"
#include "huffman.h"


int main(void)
{
	FPU_Init();
	GPIO_Init();
	USART2_Init();
	SYSTICK_Init();
	printf("\r\n=================================\r\n\n");
	printf("\r\n===== PROJET HUFFMAN =====\r\n");
	printf("\r\n=================================\r\n\n");
	printf("\r\n===== Occurrences =====\r\n");
	occurence(texte, tabCaractere);
	for (uint32_t i=0; i<256;i++){
		if (tabCaractere[i] != 0){
			printf("'%c' : %lu\r\n", (char)i, tabCaractere[i]);
		}
	}
	printf("\r\n===== CREATION DES FEUILLES =====\r\n");
	creerFeuille(arbreHuffman, tabCaractere);
	printf("\r\n===== TRI =====\r\n");
	triArbre(arbreHuffman,nbrCaractereDifferent);
	afficherTabArbreHuffman(arbreHuffman, nbrCaractereDifferent);
	printf("\r\n===== CREATION DES NOEUDS =====\r\n");
	creerNoeud(arbreHuffman, nbrCaractereDifferent);
	printf("\r\n===== PARCOURS =====\r\n");
	parcourirArbre(racine);
	printf("\r\n===== CODAGE =====\r\n");
	creerCode(racine,0, 0);

}
