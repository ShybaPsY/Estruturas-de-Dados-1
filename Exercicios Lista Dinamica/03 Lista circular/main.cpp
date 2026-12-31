#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaCircular.h"


int main(){
	TpCaixa *lista;
	inicializar(lista);
	
	inserir(lista, "Ivo");
	inserir(lista, "Eva");
	inserir(lista, "Rui");
	inserir(lista, "Ana");
	
	printf("Lista: ");
	exibir(lista);
	printf("Depois do ultimo vem: %s\n", ultimaCaixa(lista)->prox->nome);
	
	excluir(lista, "Ivo");
	excluir(lista, "Ana");
	if(!excluir(lista, "Bia")){
		printf("Bia nao existe\n");
	}
	printf("Lista: ");
	exibir(lista);
	esvaziar(lista);
	exibir(lista);
	
	getch();
	return 0;
}
