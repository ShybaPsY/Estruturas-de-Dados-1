#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include <math.h>
#include <time.h>
#include <direct.h>
#include <conio.h>
#include "functions.h"

//Lista de arquivo texto, o numero da opcao e o numero do exercicio

int menu(){
	int op;
	printf("\n 1 Tudo maiusculo                 2 Contar letras, espacos e linhas\n");
	printf(" 3 Comparar dois arquivos         4 Iniciais em maiusculo\n");
	printf(" 5 Gerar apostas                  6 Conferir apostas\n");
	printf(" 7 Criptografar                   8 Descriptografar\n");
	printf(" 9 Palavras com vogal no inicio  10 Contagem de 1 a 1000\n");
	printf("11 Linhas numeradas              12 Linha com mais uma letra\n");
	printf("13 Linha com mais uma palavra    14 Vogais por @\n");
	printf("15 Trocar letra por caractere    16 Validar parenteses\n");
	printf("17 Editor de texto               18 Traduzir arquivo\n");
	printf("19 Grep                          20 Sed\n");
	printf("21 Validar begin e end           22 Cadastrar alunos\n");
	printf("23 Situacao dos alunos           24 Visualizador\n");
	printf("25 Tudo maiusculo (no mesmo)     26 Iniciais em maiusculo (no mesmo)\n");
	printf("27 Criptografar (no mesmo)       28 Vogais por @ (no mesmo)\n");
	printf(" 0 Sair\n");
	printf("Opcao: ");
	scanf("%d", &op);
	return op;
}

void lerTexto(const char msg[50], char texto[100]){
	printf("%s: ", msg);
	fflush(stdin);
	gets(texto);
}

int main(){
	char nomeArq[100], nomeNovo[100], aux[100], aux2[100];
	int op, letras, espacos, linhas, vezes, i, dezenas[5];
	srand(time(0));
	
	op = menu();
	while(op != 0){
		if(op >= 1 && op <= 28){
			lerTexto("Arquivo", nomeArq);
		}
		if(op==1 || op==4 || op==7 || op==8 || op==14 || op==15 || op==18 || op==20){
			lerTexto("Arquivo novo", nomeNovo);
		}
		switch(op){
			case 1:{
				maiusculo(nomeArq, nomeNovo);
				break;
			}
			case 2:{
				contar(nomeArq, letras, espacos, linhas);
				printf("Letras: %d Espacos: %d Linhas: %d\n", letras, espacos, linhas);
				break;
			}
			case 3:{
				lerTexto("Segundo arquivo", aux);
				if(identicos(nomeArq, aux)){
					printf("Os arquivos sao identicos\n");
				}
				else{
					printf("Os arquivos sao diferentes\n");
				}
				break;
			}
			case 4:{
				iniciaisMaiusculas(nomeArq, nomeNovo);
				break;
			}
			case 5:{
				printf("Quantidade de apostas: ");
				scanf("%d", &i);
				gerarApostas(nomeArq, i);
				exibirArquivo(nomeArq);
				break;
			}
			case 6:{
				printf("As 5 dezenas sorteadas: ");
				for(i=0; i<5; i++){
					scanf("%d", &dezenas[i]);
				}
				conferirApostas(nomeArq, dezenas);
				break;
			}
			case 7:{
				criptografar(nomeArq, nomeNovo, 1);
				break;
			}
			case 8:{
				criptografar(nomeArq, nomeNovo, -1);
				break;
			}
			case 9:{
				printf("Palavras que comecam com vogal: %d\n", palavrasComVogal(nomeArq));
				break;
			}
			case 10:{
				lerTexto("Seu nome", aux);
				contagem(nomeArq, aux);
				break;
			}
			case 11:{
				numerarLinhas(nomeArq);
				break;
			}
			case 12:{
				lerTexto("Letra", aux);
				i = linhaComMaisLetra(nomeArq, aux[0], vezes);
				if(i == 0){
					printf("A letra nao aparece\n");
				}
				else{
					printf("Linha %d, com %d vez(es)\n", i, vezes);
				}
				break;
			}
			case 13:{
				lerTexto("Palavra", aux);
				i = linhaComMaisPalavra(nomeArq, aux, vezes);
				if(i == 0){
					printf("A palavra nao aparece\n");
				}
				else{
					printf("Linha %d, com %d vez(es)\n", i, vezes);
				}
				break;
			}
			case 14:{
				trocarVogais(nomeArq, nomeNovo);
				break;
			}
			case 15:{
				lerTexto("Letra", aux);
				lerTexto("Caractere especial", aux2);
				trocarLetra(nomeArq, nomeNovo, aux[0], aux2[0]);
				break;
			}
			case 16:{
				if(validarParenteses(nomeArq)){
					printf("Parenteses corretos\n");
				}
				else{
					printf("Parenteses com problema\n");
				}
				break;
			}
			case 17:{
				editor(nomeArq);
				break;
			}
			case 18:{
				lerTexto("Arquivo do dicionario", aux);
				cadastrarPalavras(aux);
				traduzir(nomeArq, aux, nomeNovo);
				break;
			}
			case 19:{
				lerTexto("Palavra", aux);
				printf("%d linha(s)\n", grep(nomeArq, aux));
				break;
			}
			case 20:{
				lerTexto("Palavra original", aux);
				lerTexto("Palavra substituta", aux2);
				sed(nomeArq, nomeNovo, aux, aux2);
				break;
			}
			case 21:{
				if(validarPascal(nomeArq)){
					printf("Begin e end corretos\n");
				}
				else{
					printf("Begin e end com problema\n");
				}
				break;
			}
			case 22:{
				cadastrarAlunos(nomeArq);
				break;
			}
			case 23:{
				situacaoAlunos(nomeArq);
				break;
			}
			case 24:{
				visualizador(nomeArq);
				break;
			}
			case 25:{
				maiusculoMesmo(nomeArq);
				break;
			}
			case 26:{
				iniciaisMesmo(nomeArq);
				break;
			}
			case 27:{
				lerTexto("[C]riptografar ou [D]escriptografar", aux);
				if(toupper(aux[0]) == 'D'){
					criptografarMesmo(nomeArq, -1);
				}
				else{
					criptografarMesmo(nomeArq, 1);
				}
				break;
			}
			case 28:{
				trocarVogaisMesmo(nomeArq);
				break;
			}
		}
		op = menu();
	}
	
	return 0;
}
