#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>

//Exercicio 3 - lista A B C D E, dizer o que cada expressao acessa
//resposta: a)A  b)B  c)D  d)C  e)NULL  f)A  g)B  h)C  i)C  j)NULL

struct TpCaixa{
	char info[10];
	TpCaixa *ant, *prox;
};

void inserirFim(TpCaixa *&lista, const char info[10]){
	TpCaixa *caixa = new TpCaixa, *atual;
	strcpy(caixa->info, info);
	caixa->ant = caixa->prox = NULL;
	if(lista == NULL){
		lista = caixa;
	}
	else{
		atual = lista;
		while(atual->prox != NULL){
			atual = atual->prox;
		}
		atual->prox = caixa;
		caixa->ant = atual;
	}
}

int main(){
	TpCaixa *lista=NULL, *temp;
	
	inserirFim(lista, "A");
	inserirFim(lista, "B");
	inserirFim(lista, "C");
	inserirFim(lista, "D");
	inserirFim(lista, "E");
	
	printf("a) %s\n", lista->info);
	printf("b) %s\n", lista->prox->info);
	printf("c) %s\n", lista->prox->prox->prox->info);
	printf("d) %s\n", lista->prox->prox->info);
	if(lista->prox->prox->prox->prox->prox == NULL){
		printf("e) NULL\n");
	}
	printf("f) %s\n", lista->prox->ant->info);
	printf("g) %s\n", lista->prox->prox->ant->info);
	printf("h) %s\n", lista->prox->ant->prox->prox->info);
	printf("i) %s\n", lista->prox->prox->ant->prox->info);
	if(lista->ant == NULL){
		printf("j) NULL\n");
	}
	
	while(lista != NULL){
		temp = lista;
		lista = lista->prox;
		delete(temp);
	}
	
	getch();
	return 0;
}
