#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaDupla.h"

//Exercicios 1 e 2 - inclusao ordenada, exclusao e varredura nos dois sentidos

char menu(){
	printf("\n[A] Inserir\n");
	printf("[B] Excluir\n");
	printf("[C] Exibir em ordem crescente\n");
	printf("[D] Exibir em ordem decrescente\n");
	printf("[ESC] Sair\n\n");
	return toupper(getch());
}

int main(){
	TpCaixa *lista;
	char op, info[20];
	inicializar(lista);
	
	do{
		op = menu();
		switch(op){
			case 'A':{
				printf("Elemento: ");
				fflush(stdin);
				gets(info);
				inserirOrdenado(lista, info);
				break;
			}
			case 'B':{
				printf("Elemento: ");
				fflush(stdin);
				gets(info);
				if(excluir(lista, info)){
					printf("Excluido\n");
				}
				else{
					printf("Elemento nao existe\n");
				}
				break;
			}
			case 'C':{
				exibirCrescente(lista);
				break;
			}
			case 'D':{
				exibirDecrescente(lista);
				break;
			}
		}
	}while(op != 27);
	esvaziar(lista);
	
	return 0;
}
