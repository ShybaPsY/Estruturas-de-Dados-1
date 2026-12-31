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

//Exercicio 4 - busca, intercalar, dividir, copiar e ordenar

//le ate digitar 0
void lerLista(TpCaixa *&lista){
	int aux;
	scanf("%d", &aux);
	while(aux != 0){
		inserirFim(lista, aux);
		scanf("%d", &aux);
	}
}

int main(){
	TpCaixa *l1, *l2, *l3, *copia, *vet[MAXK];
	int i, k, aux;
	inicializar(l1);
	inicializar(l2);
	
	printf("Valores da lista 1 (0 termina): ");
	lerLista(l1);
	printf("Valores da lista 2 (0 termina): ");
	lerLista(l2);
	
	printf("Valor para procurar na lista 1: ");
	scanf("%d", &aux);
	if(buscaExaustiva(l1, aux) != NULL){
		printf("Encontrado\n");
	}
	else{
		printf("Nao encontrado\n");
	}
	
	copiar(l1, copia);
	ordenar(copia, 'D');
	printf("Copia da lista 1 em ordem decrescente: ");
	exibir(copia);
	
	ordenar(l1, 'C');
	ordenar(l2, 'C');
	printf("Lista 1 ordenada: ");
	exibir(l1);
	printf("Lista 2 ordenada: ");
	exibir(l2);
	
	intercalar(l1, l2, l3);
	printf("Intercaladas: ");
	exibir(l3);
	printf("Invertida: ");
	exibirInvertido(l3);
	
	do{
		printf("Dividir em quantas listas (1 a %d)? ", MAXK);
		scanf("%d", &k);
	}while(k<1 || k>MAXK);
	dividir(l3, vet, k);
	for(i=0; i<k; i++){
		printf("Parte %d: ", i+1);
		exibir(vet[i]);
		esvaziar(vet[i]);
	}
	esvaziar(copia);
	
	getch();
	return 0;
}
