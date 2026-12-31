#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "functions.h"

//Exercicio 1 - cadastro de cidades em arquivo binario

char menu(){
	printf("\n[A] Validar arquivo\n");
	printf("[B] Cadastrar cidades\n");
	printf("[C] Consultar populacao\n");
	printf("[D] Ordenar pelo nome\n");
	printf("[E] Exibir\n");
	printf("[F] Ordenar pela populacao (decrescente)\n");
	printf("[ESC] Finalizar\n\n");
	return toupper(getch());
}

int main(){
	char op, nomeArq[50], nome[50];
	strcpy(nomeArq, "Cidades.dat");
	
	do{
		op = menu();
		switch(op){
			case 'A':{
				validarArquivo(nomeArq);
				break;
			}
			case 'B':{
				cadastrar(nomeArq);
				break;
			}
			case 'C':{
				printf("Nome da cidade: ");
				fflush(stdin);
				gets(nome);
				consultar(nomeArq, nome);
				break;
			}
			case 'D':{
				ordenar(nomeArq, 'N');
				break;
			}
			case 'E':{
				exibir(nomeArq);
				break;
			}
			case 'F':{
				ordenar(nomeArq, 'P');
				break;
			}
		}
	}while(op != 27);
	
	return 0;
}
