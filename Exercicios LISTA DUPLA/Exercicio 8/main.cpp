#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaChave.h"

//Exercicio 8 - lista ordenada com chave e nome

int main(){
	TpCaixa *l1, *l2, *l3, *aux;
	inicializar(l1);
	inicializar(l2);
	
	inserir(l1, 30, "Rui");
	inserir(l1, 10, "Ana");
	inserir(l1, 50, "Ivo");
	inserir(l1, 20, "Eva");
	if(!inserir(l1, 20, "Bia")){
		printf("A chave 20 ja existe\n");
	}
	printf("Lista 1: ");
	exibir(l1);
	
	aux = busca(l1, 30);
	if(aux != NULL){
		printf("Chave 30: %s\n", aux->nome);
	}
	excluir(l1, 10);
	if(!excluir(l1, 99)){
		printf("A chave 99 nao existe\n");
	}
	printf("Lista 1: ");
	exibir(l1);
	
	copiar(l1, l2);
	printf("Lista 2 (copia): ");
	exibir(l2);
	
	esvaziar(l2);
	inserir(l2, 60, "Davi");
	inserir(l2, 70, "Caio");
	concatenar(l1, l2);
	printf("Concatenada: ");
	exibir(l1);
	
	inserir(l2, 25, "Lia");
	inserir(l2, 5, "Abel");
	inserir(l2, 80, "Nina");
	intercalar(l1, l2, l3);
	printf("Intercalada: ");
	exibir(l3);
	esvaziar(l3);
	
	getch();
	return 0;
}
