#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaCircPrior.h"

//Exercicio 6 - teste da fila circular com prioridades

char menu(){
	printf("\n[A] Inserir\n[B] Retirar\n[C] Exibir\n[ESC] Sair\n");
	return toupper(getch());
}

int main(){
	TpFilaCirc f;
	TpElemento aux;
	char op;
	inicializar(f);
	
	do{
		op = menu();
		switch(op){
			case 'A':{
				if(filaCheia(f.qtde)){
					printf("Fila cheia\n");
				}
				else{
					printf("Valor: ");
					scanf("%d", &aux.valor);
					do{
						printf("Prioridade (A, B ou C): ");
						aux.prioridade = toupper(getche());
						printf("\n");
					}while(aux.prioridade<'A' || aux.prioridade>'C');
					inserir(f, aux);
					exibir(f);
				}
				break;
			}
			case 'B':{
				if(filaVazia(f.qtde)){
					printf("Fila vazia\n");
				}
				else{
					aux = retirar(f);
					printf("Retirado: %d %c\n", aux.valor, aux.prioridade);
					exibir(f);
				}
				break;
			}
			case 'C':{
				exibir(f);
				break;
			}
		}
	}while(op != 27);
	
	return 0;
}
