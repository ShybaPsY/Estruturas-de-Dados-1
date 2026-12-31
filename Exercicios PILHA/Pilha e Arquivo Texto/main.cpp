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

//a) gera um arquivo com 2000 letras maiusculas sorteadas, uma por linha
//b) consome o arquivo sorteando PUSH e POP e conta quantas vezes a pilha encheu

void gerarArquivo(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "w");
	int i;
	for(i=0; i<2000; i++){
		fprintf(arq, "%c\n", rand()%26 + 65);
	}
	fclose(arq);
}

void consumirArquivo(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "r");
	TpPilha p;
	char letra;
	int cheia=0, lidas=0;
	inicializar(p);
	
	if(arq == NULL){
		printf("Arquivo nao existe");
	}
	else{
		fscanf(arq, "%c\n", &letra);
		while(lidas < 2000){
			if(rand()%2 == 1){
				if(!pilhaCheia(p.topo)){ //so le a proxima se couber na pilha
					inserir(p, letra);
					lidas++;
					printf("\nPUSH %c -> ", letra);
					if(pilhaCheia(p.topo)){
						cheia++;
					}
					fscanf(arq, "%c\n", &letra);
				}
				else{
					printf("\nPilha cheia -> ");
				}
			}
			else{
				if(!pilhaVazia(p.topo)){
					printf("\nPOP %c -> ", retirar(p));
				}
				else{
					printf("\nPilha vazia -> ");
				}
			}
			exibir(p);
		}
		fclose(arq);
		printf("\n\nLetras lidas: %d", lidas);
		printf("\nA pilha ficou cheia %d vezes\n", cheia);
	}
}

int main(){
	srand(time(NULL));
	
	gerarArquivo("Letras.txt");
	consumirArquivo("Letras.txt");
	
	getch();
	return 0;
}
