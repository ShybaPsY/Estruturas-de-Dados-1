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
#define MAXP 10

//Exercicio 4 - n pilhas em um vetor, a operacao e a pilha saem por sorteio

int main(){
	TpPilha p[MAXP];
	int n, i, pos, valor;
	srand(time(0));
	
	do{
		printf("Quantidade de pilhas (1 a %d): ", MAXP);
		scanf("%d", &n);
	}while(n<1 || n>MAXP);
	
	for(i=0; i<n; i++){
		inicializar(p[i]);
	}
	
	do{
		pos = rand()%n;
		if(rand()%2 == 1){
			if(!pilhaCheia(p[pos].topo)){
				valor = rand()%100;
				inserir(p[pos], valor);
				printf("PUSH na pilha %d: %d\n", pos+1, valor);
			}
			else{
				printf("Pilha %d cheia\n", pos+1);
			}
		}
		else{
			if(!pilhaVazia(p[pos].topo)){
				printf("POP na pilha %d: %d\n", pos+1, retirar(p[pos]));
			}
			else{
				printf("Pilha %d vazia\n", pos+1);
			}
		}
		Sleep(300);
	}while(!kbhit());
	getch();
	
	for(i=0; i<n; i++){
		printf("\n\nPilha %d:", i+1);
		exibir(p[i]);
	}
	
	getch();
	return 0;
}
