#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaPrior.h"
#define MAXCAIXA 4

//Exercicio 4 - fila de um supermercado com ate 4 caixas
//a cada 3 ut chega uma pessoa, cada caixa tem o seu tempo de atendimento

struct TpCaixa{
	int tempo;    //quanto demora para atender uma pessoa
	int falta;    //quanto falta para liberar, 0 = livre
	int atendidos;
};

void nomePrioridade(int prioridade){
	switch(prioridade){
		case 2:{
			printf("Gestante");
			break;
		}
		case 1:{
			printf("Idoso");
			break;
		}
		default:{
			printf("Normal");
		}
	}
}

void exibir(TpFila f){
	TpPessoa aux;
	printf("\nFila:");
	if(filaVazia(f.fim)){
		printf(" vazia");
	}
	while(!filaVazia(f.fim)){
		aux = retirar(f);
		printf(" [");
		nomePrioridade(aux.prioridade);
		printf("]");
	}
}

void sortearPessoa(TpPessoa &pessoa, int ut){
	int op = rand()%10;
	if(op == 0){
		pessoa.prioridade = 2;
	}
	else{
		if(op <= 3){
			pessoa.prioridade = 1;
		}
		else{
			pessoa.prioridade = 0;
		}
	}
	pessoa.chegada = ut;
}

int main(){
	TpFila f;
	TpPessoa pessoa;
	TpCaixa caixa[MAXCAIXA];
	int qtdeCaixas, i, ut=0, atendidos=0, espera=0, desistiu=0;
	inicializar(f);
	srand(time(0));
	
	do{
		printf("Quantidade de caixas abertos (1 a %d): ", MAXCAIXA);
		scanf("%d", &qtdeCaixas);
	}while(qtdeCaixas<1 || qtdeCaixas>MAXCAIXA);
	
	caixa[0].tempo = 5;
	caixa[1].tempo = 2;
	caixa[2].tempo = 4;
	caixa[3].tempo = 7;
	for(i=0; i<MAXCAIXA; i++){
		caixa[i].falta = 0;
		caixa[i].atendidos = 0;
	}
	
	do{
		printf("\n\nUT %d", ut);
		
		if(ut%3 == 0){
			sortearPessoa(pessoa, ut);
			if(!filaCheia(f.fim)){
				inserir(f, pessoa);
				printf("\nChegou: ");
				nomePrioridade(pessoa.prioridade);
			}
			else{
				desistiu++;
				printf("\nFila cheia, a pessoa foi embora");
			}
		}
		
		for(i=0; i<qtdeCaixas; i++){
			if(caixa[i].falta > 0){
				caixa[i].falta--;
			}
			if(caixa[i].falta == 0 && !filaVazia(f.fim)){
				pessoa = retirar(f);
				caixa[i].falta = caixa[i].tempo;
				caixa[i].atendidos++;
				atendidos++;
				espera += ut - pessoa.chegada;
				printf("\nCaixa %d chamou: ", i+1);
				nomePrioridade(pessoa.prioridade);
				printf(" (esperou %d ut)", ut - pessoa.chegada);
			}
		}
		
		exibir(f);
		ut++;
		Sleep(500);
	}while(!kbhit());
	getch();
	
	printf("\n\nPessoas atendidas: %d", atendidos);
	for(i=0; i<qtdeCaixas; i++){
		printf("\nCaixa %d: %d", i+1, caixa[i].atendidos);
	}
	printf("\nPessoas que foram embora: %d", desistiu);
	if(atendidos > 0){
		printf("\nTempo medio ate ser atendido: %.2f ut\n", (float)espera/atendidos);
	}
	
	getch();
	return 0;
}
