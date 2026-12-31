#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaOrdenada.h"


int main(){
	TpCaixa *lista;
	inicializar(lista);
	
	inserir(lista, "Ivo");
	inserir(lista, "Eva");
	inserir(lista, "Rui");
	inserir(lista, "Ana");
	inserir(lista, "Abel");
	
	printf("Lista: ");
	exibir(lista);
	excluir(lista, "Abel");
	excluir(lista, "Eva");
	excluir(lista, "Rui");
	if(!excluir(lista, "Bia")){
		printf("Bia nao existe\n");
	}
	printf("Lista: ");
	exibir(lista);
	esvaziar(lista);
	
	getch();
	return 0;
}
