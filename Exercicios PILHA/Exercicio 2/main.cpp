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

//Exercicio 2 - exclui um elemento qualquer da pilha

bool excluir(TpPilha &p, int elem){
	TpPilha aux;
	bool achou = false;
	inicializar(aux);
	
	//tira tudo de cima do elemento, tira ele e devolve o resto
	while(!pilhaVazia(p.topo) && ultimoValor(p) != elem){
		inserir(aux, retirar(p));
	}
	if(!pilhaVazia(p.topo)){
		retirar(p);
		achou = true;
	}
	while(!pilhaVazia(aux.topo)){
		inserir(p, retirar(aux));
	}
	return achou;
}

int main(){
	TpPilha p;
	int elem;
	inicializar(p);
	
	inserir(p, 34);
	inserir(p, 87);
	inserir(p, 32);
	inserir(p, 45);
	inserir(p, 28);
	inserir(p, 74);
	inserir(p, 56);
	inserir(p, 41);
	inserir(p, 23);
	
	exibir(p);
	printf("\n\nElemento a ser excluido: ");
	scanf("%d", &elem);
	
	if(excluir(p, elem)){
		printf("\nResultante:");
		exibir(p);
	}
	else{
		printf("\nElemento nao existe");
	}
	
	getch();
	return 0;
}
