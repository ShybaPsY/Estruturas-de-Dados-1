#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaDuplaCirc.h"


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
	printf("Invertida: ");
	exibirInvertido(lista);
	
	excluir(lista, "Abel");
	excluir(lista, "Rui");
	printf("Lista: ");
	exibir(lista);
	printf("Invertida: ");
	exibirInvertido(lista);
	esvaziar(lista);
	exibir(lista);
	
	getch();
	return 0;
}
