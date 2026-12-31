#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadFilaCirc.h"

//Exercicio 3 - simula as tarefas de um processador
//a cada 2 ut chega uma tarefa sorteada, a que esta no inicio da fila esta sendo executada

void nomeTarefa(int tipo){
	switch(tipo){
		case 0:{
			printf("Impressao");
			break;
		}
		case 1:{
			printf("Gravacao interna");
			break;
		}
		case 2:{
			printf("Leitura");
			break;
		}
		case 3:{
			printf("Gravacao externa");
			break;
		}
	}
}

int tempoTarefa(int tipo){
	int tempo;
	switch(tipo){
		case 0:{
			tempo = 3;
			break;
		}
		case 1:{
			tempo = 5;
			break;
		}
		case 2:{
			tempo = 4;
			break;
		}
		default:{
			tempo = 8;
		}
	}
	return tempo;
}

void exibir(TpFilaCirc f){
	TpTarefa aux;
	printf("\nFila:");
	if(filaVazia(f.qtde)){
		printf(" vazia");
	}
	while(!filaVazia(f.qtde)){
		aux = retirar(f);
		printf(" [");
		nomeTarefa(aux.tipo);
		printf(" %d]", aux.tempo);
	}
}

int main(){
	TpFilaCirc f;
	TpTarefa tarefa;
	int ut=0, feitas=0, recusadas=0;
	inicializar(f);
	srand(time(0));
	
	do{
		printf("\n\nUT %d", ut);
		
		//executa 1 ut da tarefa que esta no inicio
		if(!filaVazia(f.qtde)){
			f.fila[f.inicio].tempo--;
			if(f.fila[f.inicio].tempo == 0){
				tarefa = retirar(f);
				feitas++;
				printf("\nTerminou: ");
				nomeTarefa(tarefa.tipo);
			}
		}
		
		if(ut%2 == 0){
			tarefa.tipo = rand()%4;
			tarefa.tempo = tempoTarefa(tarefa.tipo);
			if(!filaCheia(f.qtde)){
				inserir(f, tarefa);
				printf("\nChegou: ");
				nomeTarefa(tarefa.tipo);
			}
			else{
				recusadas++;
				printf("\nFila cheia, tarefa recusada");
			}
		}
		
		exibir(f);
		ut++;
		Sleep(500);
	}while(!kbhit());
	getch();
	
	printf("\n\nTarefas feitas: %d\nTarefas na fila: %d\nTarefas recusadas: %d\n", feitas, f.qtde, recusadas);
	
	getch();
	return 0;
}
