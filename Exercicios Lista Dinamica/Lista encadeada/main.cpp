#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "TadLista.h"

//Lista dinamica encadeada, a letra da opcao e a letra do exercicio

char menu(){
	printf("\n\n[A] Exibir o primeiro\n");
	printf("[B] Exibir o ultimo\n");
	printf("[C] Inserir no fim\n");
	printf("[D] Inserir entre dois\n");
	printf("[E] Consultar\n");
	printf("[F] Exibir todos\n");
	printf("[G] Excluir um\n");
	printf("[H] Excluir todos\n");
	printf("[I] Inserir ordenado (a lista ja tem que estar em ordem)\n");
	printf("[ESC] Sair\n\n");
	return toupper(getch());
}

void lerNome(const char msg[30], char nome[20]){
	printf("%s: ", msg);
	fflush(stdin);
	gets(nome);
}

int main(){
	TpCaixa *lista;
	char op, nome[20], nome1[20], nome2[20];
	inicializar(lista);
	
	do{
		op = menu();
		switch(op){
			case 'A':{
				exibirPrimeiro(lista);
				break;
			}
			case 'B':{
				exibirUltimo(lista);
				break;
			}
			case 'C':{
				lerNome("Nome", nome);
				inserirFim(lista, nome);
				break;
			}
			case 'D':{
				lerNome("Depois de", nome1);
				lerNome("Antes de", nome2);
				lerNome("Nome", nome);
				if(!inserirEntre(lista, nome1, nome2, nome)){
					printf("Esses dois nao estao juntos na lista\n");
				}
				break;
			}
			case 'E':{
				lerNome("Nome", nome);
				if(buscaExaustiva(lista, nome) != NULL){
					printf("%s esta na lista\n", nome);
				}
				else{
					printf("%s nao esta na lista\n", nome);
				}
				break;
			}
			case 'F':{
				printf("Lista: ");
				exibirRecursivo(lista);
				break;
			}
			case 'G':{
				lerNome("Nome", nome);
				if(excluir(lista, nome)){
					printf("Excluido\n");
				}
				else{
					printf("Nome nao existe\n");
				}
				break;
			}
			case 'H':{
				printf("[R]ecursivo ou [N]ao recursivo? ");
				if(toupper(getche()) == 'R'){
					excluirTodosRecursivo(lista);
				}
				else{
					excluirTodos(lista);
				}
				break;
			}
			case 'I':{
				lerNome("Nome", nome);
				inserirOrdenado(lista, nome);
				break;
			}
		}
	}while(op != 27);
	excluirTodos(lista);
	
	return 0;
}
