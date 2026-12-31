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

//Exercicios 2 a 6 - vendas por vendedor e por mes no arquivo VENDAS.DAT

char menu(){
	printf("\n[A] Incluir venda\n");
	printf("[B] Alterar valor\n");
	printf("[C] Excluir vendedor\n");
	printf("[D] Quem mais vendeu no mes\n");
	printf("[E] Exibir\n");
	printf("[ESC] Sair\n\n");
	return toupper(getch());
}

int main(){
	char op, nomeArq[50];
	strcpy(nomeArq, "VENDAS.DAT");
	criarArquivo(nomeArq);
	
	do{
		op = menu();
		switch(op){
			case 'A':{
				incluir(nomeArq);
				break;
			}
			case 'B':{
				alterar(nomeArq);
				break;
			}
			case 'C':{
				excluir(nomeArq);
				break;
			}
			case 'D':{
				maiorVendedor(nomeArq);
				break;
			}
			case 'E':{
				exibir(nomeArq);
				break;
			}
		}
	}while(op != 27);
	
	return 0;
}
