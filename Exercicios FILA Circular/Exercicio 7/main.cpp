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

//Exercicio 7 - fila com prioridades alimentada pelo arquivo DadosVeiculos.csv
//nao tem interacao, a insercao e a remocao saem por sorteio ate acabar tudo

int main(){
	FILE *arq = fopen("DadosVeiculos.csv", "r");
	TpFila f;
	TpVeiculo veiculo, saiu;
	char cabecalho[100];
	int inseridos=0, retirados=0, lidos;
	inicializar(f);
	srand(time(0));
	
	if(arq == NULL){
		printf("Arquivo DadosVeiculos.csv nao encontrado");
	}
	else{
		fgets(cabecalho, 100, arq); //a primeira linha e o nome das colunas
		lidos = fscanf(arq, "%[^,],%[^,],%[^,],%c\n", veiculo.id, veiculo.cor, veiculo.fab, &veiculo.prioridade);
		
		while(lidos == 4 || !filaVazia(f.fim)){
			if(rand()%2 == 1){
				if(lidos == 4 && !filaCheia(f.fim)){
					inserir(f, veiculo);
					inseridos++;
					printf("\nINSERIU %s (prioridade %c)\n", veiculo.id, veiculo.prioridade);
					exibir(f);
					Sleep(300);
					lidos = fscanf(arq, "%[^,],%[^,],%[^,],%c\n", veiculo.id, veiculo.cor, veiculo.fab, &veiculo.prioridade);
				}
			}
			else{
				if(!filaVazia(f.fim)){
					saiu = retirar(f);
					retirados++;
					printf("\nRETIROU %s (prioridade %c)\n", saiu.id, saiu.prioridade);
					exibir(f);
					Sleep(300);
				}
			}
		}
		fclose(arq);
		printf("\nInseridos: %d\nRetirados: %d\n", inseridos, retirados);
	}
	
	getch();
	return 0;
}
