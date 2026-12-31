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

//Exercicio 6 - grava em outro arquivo o conteudo invertido
//a pilha e de char e tem limite, entao o arquivo pode ter no maximo MAXPILHA caracteres

bool inverterArquivo(char nomeArq[50], char nomeNovo[50]){
	FILE *arq = fopen(nomeArq, "r");
	FILE *novo;
	TpPilha p;
	int c;
	bool coube = false;
	inicializar(p);
	
	if(arq == NULL){
		printf("Arquivo nao existe\n");
	}
	else{
		c = fgetc(arq);
		while(!feof(arq) && !pilhaCheia(p.topo)){
			inserir(p, c);
			c = fgetc(arq);
		}
		if(feof(arq)){
			coube = true;
			novo = fopen(nomeNovo, "w");
			while(!pilhaVazia(p.topo)){
				fputc(retirar(p), novo);
			}
			fclose(novo);
		}
		else{
			printf("Arquivo grande demais para a pilha\n");
		}
		fclose(arq);
	}
	return coube;
}

int main(){
	char nomeArq[50], nomeNovo[50];
	
	printf("Arquivo de entrada: ");
	gets(nomeArq);
	printf("Arquivo de saida: ");
	gets(nomeNovo);
	
	if(inverterArquivo(nomeArq, nomeNovo)){
		printf("Arquivo invertido gravado em %s\n", nomeNovo);
	}
	
	getch();
	return 0;
}
