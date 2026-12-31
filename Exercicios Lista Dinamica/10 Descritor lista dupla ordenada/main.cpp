#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadListaDuplaDesc.h"


int main(){
	TpDesc d;
	inicializar(d);
	
	inserir(d, "Ivo");
	inserir(d, "Eva");
	inserir(d, "Rui");
	inserir(d, "Ana");
	inserir(d, "Abel");
	
	printf("Lista: ");
	exibir(d);
	printf("Invertida: ");
	exibirInvertido(d);
	
	excluir(d, "Eva");
	excluir(d, "Abel");
	excluir(d, "Rui");
	if(!excluir(d, "Bia")){
		printf("Bia nao existe\n");
	}
	printf("Lista: ");
	exibir(d);
	printf("Invertida: ");
	exibirInvertido(d);
	excluir(d, "Ana");
	excluir(d, "Ivo");
	exibir(d);
	
	getch();
	return 0;
}
