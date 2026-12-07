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

	occurence(texte, tabCaractere);
	printf("\r\n=======================\r\n");
	printf("\r\n===== Occurrences =====\r\n");
	printf("\r\n=======================\r\n");
	for (uint32_t i=0; i<256;i++){
		if (tabCaractere[i] != 0){
			printf("'%c' : %lu\r\n", (char)i, tabCaractere[i]);
		}
	}
	printf("\r\n===== Fin des occurrences =====\r\n");
	creerFeuille(arbreHuffman, tabCaractere);
	triArbre(arbreHuffman,nbrCaractereDifferent);
	afficherTabArbreHuffman(arbreHuffman, nbrCaractereDifferent);
	creerNoeud(arbreHuffman, nbrCaractereDifferent);
	parcourirArbre(racine);

}
