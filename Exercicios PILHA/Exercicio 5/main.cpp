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

//Exercicio 5 - exibe um vetor invertido usando pilha

void exibirInvertido(int vet[MAXPILHA], int tl){
	TpPilha p;
	int i;
	inicializar(p);
	
	for(i=0; i<tl; i++){
		inserir(p, vet[i]);
	}
	while(!pilhaVazia(p.topo)){
		printf("%d ", retirar(p));
	}
}

int main(){
	int vet[MAXPILHA] = {456, 123, 543, 997, 890, 547, 854};
	int tl = 7, i;
	
	printf("Vetor: ");
	for(i=0; i<tl; i++){
		printf("%d ", vet[i]);
	}
	printf("\nInvertido: ");
	exibirInvertido(vet, tl);
	
	getch();
	return 0;
}
