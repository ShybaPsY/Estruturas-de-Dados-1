#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaHead.h"

//Exercicio 5 - lista dupla com o no head

int main(){
	TpCaixa *head;
	int i;
	inicializar(head);
	
	for(i=10; i<=50; i+=10){
		inserir(head, i);
	}
	printf("Lista: ");
	exibir(head);
	
	excluir(head, 10); //o primeiro
	excluir(head, 30); //do meio
	excluir(head, 50); //o ultimo
	printf("Lista: ");
	exibir(head);
	printf("Invertida: ");
	exibirInvertido(head);
	
	if(busca(head, 20) != NULL){
		printf("20 esta na lista\n");
	}
	if(!excluir(head, 30)){
		printf("30 nao esta na lista\n");
	}
	
	excluir(head, 20);
	excluir(head, 40);
	if(listaVazia(head)){
		printf("Lista vazia\n");
	}
	esvaziar(head);
	
	getch();
	return 0;
}
