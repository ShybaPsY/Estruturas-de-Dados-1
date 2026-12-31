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

//Exercicio 1 - concatena a pilha 2 em cima da pilha 1

bool concatenar(TpPilha &p1, TpPilha &p2){
	TpPilha aux;
	inicializar(aux);
	
	if(p1.topo + p2.topo + 2 > MAXPILHA){
		return false;
	}
	else{
		//passa pela auxiliar para nao inverter a ordem
		while(!pilhaVazia(p2.topo)){
			inserir(aux, retirar(p2));
		}
		while(!pilhaVazia(aux.topo)){
			inserir(p1, retirar(aux));
		}
		return true;
	}
}

int main(){
	TpPilha p1, p2;
	inicializar(p1);
	inicializar(p2);
	
	inserir(p1, 34);
	inserir(p1, 87);
	inserir(p1, 32);
	inserir(p1, 45);
	
	inserir(p2, 28);
	inserir(p2, 74);
	inserir(p2, 56);
	inserir(p2, 41);
	inserir(p2, 23);
	
	printf("Pilha 1:");
	exibir(p1);
	printf("\n\nPilha 2:");
	exibir(p2);
	
	if(concatenar(p1, p2)){
		printf("\n\nResultante:");
		exibir(p1);
	}
	else{
		printf("\n\nNao cabe tudo na pilha 1");
	}
	
	getch();
	return 0;
}
