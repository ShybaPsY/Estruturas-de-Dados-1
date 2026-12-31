#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadPilha.h"

//Exercicio 9 - escreve as palavras da frase na ordem reversa

void PalavrasOrdemReversa(char frase[100]){
	TpPilha p;
	char palavra[100];
	int i=0, j;
	inicializar(p);
	
	while(frase[i] != '\0'){
		while(frase[i] == ' '){
			i++;
		}
		j=0;
		while(frase[i] != ' ' && frase[i] != '\0'){
			palavra[j++] = frase[i++];
		}
		palavra[j] = '\0';
		if(j > 0){
			inserir(p, palavra);
		}
	}
	while(!pilhaVazia(p.topo)){
		retirar(p, palavra);
		printf("%s ", palavra);
	}
}

int main(){
	char frase[100];
	
	printf("Frase: ");
	gets(frase);
	printf("Reversa: ");
	PalavrasOrdemReversa(frase);
	
	getch();
	return 0;
}
