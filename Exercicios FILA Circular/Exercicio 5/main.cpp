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

//Exercicio 5 - praca de pedagio com uma cabine manual e uma Sem Parar
//na manual o atendimento demora 4 ut e na Sem Parar 1 ut

struct TpCabine{
	TpFilaCirc fila;
	int tempo, falta, atendidos, espera;
};

void inicializarCabine(TpCabine &c, int tempo){
	inicializar(c.fila);
	c.tempo = tempo;
	c.falta = 0;
	c.atendidos = 0;
	c.espera = 0;
}

void atender(TpCabine &c, char nome[20], int ut){
	TpVeiculo veiculo;
	if(c.falta > 0){
		c.falta--;
	}
	if(c.falta == 0 && !filaVazia(c.fila.qtde)){
		veiculo = retirar(c.fila);
		c.falta = c.tempo;
		c.atendidos++;
		c.espera += ut - veiculo.chegada;
		printf("\nVeiculo %d atendido na %s (esperou %d ut)", veiculo.numero, nome, ut - veiculo.chegada);
	}
	printf("\nFila %s:", nome);
	exibir(c.fila);
}

void resultado(TpCabine c, char nome[20]){
	printf("\n%s: %d veiculos", nome, c.atendidos);
	if(c.atendidos > 0){
		printf(", tempo medio na fila de %.2f ut", (float)c.espera/c.atendidos);
	}
}

int main(){
	TpCabine manual, semParar;
	TpVeiculo veiculo;
	int ut=0, cont=0, desviou=0;
	inicializarCabine(manual, 4);
	inicializarCabine(semParar, 1);
	srand(time(0));
	
	do{
		printf("\n\nUT %d", ut);
		
		if(rand()%2 == 1){
			cont++;
			veiculo.numero = cont;
			veiculo.chegada = ut;
			if(rand()%2 == 1){
				if(!filaCheia(semParar.fila.qtde)){
					inserir(semParar.fila, veiculo);
					printf("\nVeiculo %d entrou na Sem Parar", cont);
				}
				else{
					desviou++;
				}
			}
			else{
				if(!filaCheia(manual.fila.qtde)){
					inserir(manual.fila, veiculo);
					printf("\nVeiculo %d entrou na Manual", cont);
				}
				else{
					desviou++;
				}
			}
		}
		
		atender(manual, "Manual", ut);
		atender(semParar, "Sem Parar", ut);
		ut++;
		Sleep(500);
	}while(!kbhit());
	getch();
	
	printf("\n");
	resultado(manual, "Manual");
	resultado(semParar, "Sem Parar");
	if(manual.atendidos + semParar.atendidos > 0){
		printf("\nTempo medio geral: %.2f ut", (float)(manual.espera + semParar.espera)/(manual.atendidos + semParar.atendidos));
	}
	printf("\nVeiculos que nao couberam na fila: %d\n", desviou);
	
	getch();
	return 0;
}
