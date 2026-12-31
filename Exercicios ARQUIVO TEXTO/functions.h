#define TAMLINHA 1000
#define MAXLINHAS 50
#define PAGINA 20

struct TpPalavra{
	char original[30], traducao[30];
};

//letra, numero, _ ou letra com acento (que passa de 127)
bool ehLetra(int c){
	return c != EOF && (isalnum(c) || c == '_' || c > 127);
}

bool ehVogal(int c){
	c = toupper(c);
	return c=='A' || c=='E' || c=='I' || c=='O' || c=='U';
}

FILE *abrir(char nomeArq[100], const char modo[5]){
	FILE *arq = fopen(nomeArq, modo);
	if(arq == NULL){
		printf("Nao foi possivel abrir o arquivo %s\n", nomeArq);
	}
	return arq;
}

//Exercicio 1
void maiusculo(char nomeArq[100], char nomeNovo[100]){
	FILE *arq = abrir(nomeArq, "r");
	FILE *novo;
	int c;
	if(arq != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(!feof(arq)){
			fputc(toupper(c), novo);
			c = fgetc(arq);
		}
		fclose(arq);
		fclose(novo);
	}
}

//Exercicio 2
void contar(char nomeArq[100], int &letras, int &espacos, int &linhas){
	FILE *arq = abrir(nomeArq, "r");
	int c, ultimo='\n';
	letras = espacos = linhas = 0;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			if(isalpha(c) || c > 127){
				letras++;
			}
			if(c == ' '){
				espacos++;
			}
			if(c == '\n'){
				linhas++;
			}
			ultimo = c;
			c = fgetc(arq);
		}
		if(ultimo != '\n'){ //a ultima linha pode nao ter o enter
			linhas++;
		}
		fclose(arq);
	}
}

//Exercicio 3
bool identicos(char nomeArq1[100], char nomeArq2[100]){
	FILE *arq1 = abrir(nomeArq1, "r");
	FILE *arq2 = abrir(nomeArq2, "r");
	int c1, c2;
	bool igual=false;
	if(arq1 != NULL && arq2 != NULL){
		c1 = fgetc(arq1);
		c2 = fgetc(arq2);
		while(c1 != EOF && c1 == c2){
			c1 = fgetc(arq1);
			c2 = fgetc(arq2);
		}
		igual = c1 == c2;
	}
	if(arq1 != NULL){
		fclose(arq1);
	}
	if(arq2 != NULL){
		fclose(arq2);
	}
	return igual;
}

//Exercicio 4
void iniciaisMaiusculas(char nomeArq[100], char nomeNovo[100]){
	FILE *arq = abrir(nomeArq, "r");
	FILE *novo;
	int c, anterior=' ';
	if(arq != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(!feof(arq)){
			if(!ehLetra(anterior)){
				fputc(toupper(c), novo);
			}
			else{
				fputc(c, novo);
			}
			anterior = c;
			c = fgetc(arq);
		}
		fclose(arq);
		fclose(novo);
	}
}

bool contido(int vet[7], int tl, int elem){
	int i=0;
	while(i<tl && vet[i]!=elem){
		i++;
	}
	return i<tl;
}

//Exercicio 5 - as apostas sao sorteadas, de 1 a 60 sem repetir
void gerarApostas(char nomeArq[100], int qtde){
	FILE *arq = fopen(nomeArq, "w");
	time_t agora = time(0);
	struct tm *hoje = localtime(&agora);
	int i, j, vet[7], num;
	for(i=1; i<=qtde; i++){
		j=0;
		while(j<7){
			num = rand()%60 + 1;
			if(!contido(vet, j, num)){
				vet[j++] = num;
			}
		}
		fprintf(arq, "%d\t%d/%d/%d", i, hoje->tm_mday, hoje->tm_mon+1, hoje->tm_year+1900);
		for(j=0; j<7; j++){
			fprintf(arq, "\t%d", vet[j]);
		}
		fprintf(arq, "\n");
	}
	fclose(arq);
}

//Exercicio 6
void conferirApostas(char nomeArq[100], int dezenas[5]){
	FILE *arq = abrir(nomeArq, "r");
	int numero, vet[7], i, acertos, terno=0, quadra=0, quina=0;
	char data[15];
	if(arq != NULL){
		while(fscanf(arq, "%d %s", &numero, data) == 2){
			for(i=0; i<7; i++){
				fscanf(arq, "%d", &vet[i]);
			}
			acertos=0;
			for(i=0; i<5; i++){
				if(contido(vet, 7, dezenas[i])){
					acertos++;
				}
			}
			switch(acertos){
				case 3:{
					printf("Aposta %d (%s) - TERNO\n", numero, data);
					terno++;
					break;
				}
				case 4:{
					printf("Aposta %d (%s) - QUADRA\n", numero, data);
					quadra++;
					break;
				}
				case 5:{
					printf("Aposta %d (%s) - QUINA\n", numero, data);
					quina++;
					break;
				}
			}
		}
		printf("Ternos: %d Quadras: %d Quinas: %d\n", terno, quadra, quina);
		fclose(arq);
	}
}

//Exercicios 7 e 8 - soma (ou tira) da letra uma chave que muda com a posicao dela
//usa rb e wb porque o resultado pode ser qualquer codigo da tabela ASCII
int codificar(int c, int pos, int sinal){
	int chave = 7 + pos%13;
	return (c + sinal*chave + 256)%256;
}

void criptografar(char nomeArq[100], char nomeNovo[100], int sinal){
	FILE *arq = abrir(nomeArq, "rb");
	FILE *novo;
	int c, pos=0;
	if(arq != NULL){
		novo = fopen(nomeNovo, "wb");
		c = fgetc(arq);
		while(!feof(arq)){
			fputc(codificar(c, pos, sinal), novo);
			pos++;
			c = fgetc(arq);
		}
		fclose(arq);
		fclose(novo);
	}
}

//Exercicio 9
int palavrasComVogal(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	int c, anterior=' ', cont=0;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			if(!ehLetra(anterior) && ehVogal(c)){
				cont++;
			}
			anterior = c;
			c = fgetc(arq);
		}
		fclose(arq);
	}
	return cont;
}

void exibirArquivo(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	int c;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			printf("%c", c);
			c = fgetc(arq);
		}
		fclose(arq);
		printf("\n");
	}
}

//Exercicio 10
void contagem(char nomeArq[100], char nome[50]){
	FILE *arq = fopen(nomeArq, "w");
	int i;
	for(i=1; i<=1000; i++){
		fprintf(arq, "%d\n", i);
	}
	fprintf(arq, "%s\n", nome);
	fclose(arq);
	exibirArquivo(nomeArq);
}

//Exercicio 11
void numerarLinhas(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	char linha[TAMLINHA];
	int num=1;
	if(arq != NULL){
		while(fgets(linha, TAMLINHA, arq) != NULL){
			printf("%d | %s", num, linha);
			num++;
		}
		printf("\n");
		fclose(arq);
	}
}

//Exercicio 12 - devolve o numero da linha, 0 se a letra nao aparece
int linhaComMaisLetra(char nomeArq[100], char letra, int &vezes){
	FILE *arq = abrir(nomeArq, "r");
	char linha[TAMLINHA];
	int num=0, maior=0, i, cont;
	vezes = 0;
	if(arq != NULL){
		while(fgets(linha, TAMLINHA, arq) != NULL){
			num++;
			cont=0;
			for(i=0; linha[i]!='\0'; i++){
				if(toupper(linha[i]) == toupper(letra)){
					cont++;
				}
			}
			if(cont > vezes){
				vezes = cont;
				maior = num;
			}
		}
		fclose(arq);
	}
	return maior;
}

//conta quantas vezes a palavra inteira aparece na linha
int contarPalavra(char linha[TAMLINHA], char palavra[50]){
	char aux[TAMLINHA];
	int i=0, j, cont=0;
	while(linha[i] != '\0'){
		while(linha[i] != '\0' && !ehLetra((unsigned char)linha[i])){
			i++;
		}
		j=0;
		while(linha[i] != '\0' && ehLetra((unsigned char)linha[i])){
			aux[j++] = linha[i++];
		}
		aux[j] = '\0';
		if(j>0 && stricmp(aux, palavra) == 0){
			cont++;
		}
	}
	return cont;
}

//Exercicio 13
int linhaComMaisPalavra(char nomeArq[100], char palavra[50], int &vezes){
	FILE *arq = abrir(nomeArq, "r");
	char linha[TAMLINHA];
	int num=0, maior=0, cont;
	vezes = 0;
	if(arq != NULL){
		while(fgets(linha, TAMLINHA, arq) != NULL){
			num++;
			cont = contarPalavra(linha, palavra);
			if(cont > vezes){
				vezes = cont;
				maior = num;
			}
		}
		fclose(arq);
	}
	return maior;
}

//Exercicio 14
void trocarVogais(char nomeArq[100], char nomeNovo[100]){
	FILE *arq = abrir(nomeArq, "r");
	FILE *novo;
	int c;
	if(arq != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(!feof(arq)){
			if(ehVogal(c)){
				fputc('@', novo);
			}
			else{
				fputc(c, novo);
			}
			c = fgetc(arq);
		}
		fclose(arq);
		fclose(novo);
	}
}

//Exercicio 15
void trocarLetra(char nomeArq[100], char nomeNovo[100], char letra, char especial){
	FILE *arq = abrir(nomeArq, "r");
	FILE *novo;
	int c;
	if(arq != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(!feof(arq)){
			if(c == letra){
				fputc(especial, novo);
			}
			else{
				fputc(c, novo);
			}
			c = fgetc(arq);
		}
		fclose(arq);
		fclose(novo);
	}
}

//Exercicio 16 - o que esta entre aspas nao conta, ex: printf(":)")
bool validarParenteses(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	int c, abertos=0, aspas=0;
	bool certo=false;
	if(arq != NULL){
		certo = true;
		c = fgetc(arq);
		while(!feof(arq) && certo){
			if(aspas != 0){
				if(c == '\\'){
					fgetc(arq); //pula o caractere depois da barra
				}
				else{
					if(c == aspas){
						aspas = 0;
					}
				}
			}
			else{
				if(c == '"' || c == '\''){
					aspas = c;
				}
				if(c == '('){
					abertos++;
				}
				if(c == ')'){
					abertos--;
					if(abertos < 0){ //fechou sem ter aberto
						certo = false;
					}
				}
			}
			c = fgetc(arq);
		}
		if(abertos != 0){
			certo = false;
		}
		fclose(arq);
	}
	return certo;
}

//Exercicio 17
void editor(char nomeArq[100]){
	FILE *arq;
	char texto[MAXLINHAS][TAMLINHA];
	int tl=0, i;
	bool fim=false;
	printf("Digite o texto, FIM em uma linha sozinha termina:\n");
	while(tl<MAXLINHAS && !fim){
		printf("%d: ", tl+1);
		gets(texto[tl]);
		if(strcmp(texto[tl], "FIM") == 0){
			fim = true;
		}
		else{
			tl++;
		}
	}
	arq = fopen(nomeArq, "w");
	for(i=0; i<tl; i++){
		fprintf(arq, "%s\n", texto[i]);
	}
	fclose(arq);
	printf("%d linha(s) gravada(s)\n", tl);
}

//Exercicio 18 - o dicionario e um arquivo binario de TpPalavra
void cadastrarPalavras(char nomeDic[100]){
	FILE *dic = fopen(nomeDic, "ab");
	TpPalavra p;
	printf("Palavra original (vazio para sair): ");
	gets(p.original);
	while(strcmp(p.original, "\0") != 0){
		printf("Traducao: ");
		gets(p.traducao);
		fwrite(&p, sizeof(TpPalavra), 1, dic);
		printf("Palavra original (vazio para sair): ");
		gets(p.original);
	}
	fclose(dic);
}

bool buscarTraducao(FILE *dic, char palavra[TAMLINHA], char traducao[30]){
	TpPalavra p;
	bool achou=false;
	fseek(dic, 0, 0);
	fread(&p, sizeof(TpPalavra), 1, dic);
	while(!feof(dic) && !achou){
		if(stricmp(p.original, palavra) == 0){
			strcpy(traducao, p.traducao);
			achou = true;
		}
		else{
			fread(&p, sizeof(TpPalavra), 1, dic);
		}
	}
	return achou;
}

void traduzir(char nomeArq[100], char nomeDic[100], char nomeNovo[100]){
	FILE *arq = abrir(nomeArq, "r");
	FILE *dic = abrir(nomeDic, "rb");
	FILE *novo;
	char palavra[TAMLINHA], traducao[30];
	int c, i;
	if(arq != NULL && dic != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(c != EOF){
			if(ehLetra(c)){
				i=0;
				while(ehLetra(c) && i<TAMLINHA-1){
					palavra[i++] = c;
					c = fgetc(arq);
				}
				palavra[i] = '\0';
				if(buscarTraducao(dic, palavra, traducao)){
					fprintf(novo, "%s", traducao);
				}
				else{
					fprintf(novo, "%s", palavra);
				}
			}
			else{
				fputc(c, novo);
				c = fgetc(arq);
			}
		}
		fclose(novo);
	}
	if(arq != NULL){
		fclose(arq);
	}
	if(dic != NULL){
		fclose(dic);
	}
}

//Exercicio 19
int grep(char nomeArq[100], char palavra[50]){
	FILE *arq = abrir(nomeArq, "r");
	char linha[TAMLINHA];
	int num=0, cont=0;
	if(arq != NULL){
		while(fgets(linha, TAMLINHA, arq) != NULL){
			num++;
			if(contarPalavra(linha, palavra) > 0){
				printf("%d: %s", num, linha);
				cont++;
			}
		}
		fclose(arq);
		printf("\n");
	}
	return cont;
}

//Exercicio 20
void sed(char nomeArq[100], char nomeNovo[100], char original[50], char substituta[50]){
	FILE *arq = abrir(nomeArq, "r");
	FILE *novo;
	char palavra[TAMLINHA];
	int c, i;
	if(arq != NULL){
		novo = fopen(nomeNovo, "w");
		c = fgetc(arq);
		while(c != EOF){
			if(ehLetra(c)){
				i=0;
				while(ehLetra(c) && i<TAMLINHA-1){
					palavra[i++] = c;
					c = fgetc(arq);
				}
				palavra[i] = '\0';
				if(strcmp(palavra, original) == 0){
					fprintf(novo, "%s", substituta);
				}
				else{
					fprintf(novo, "%s", palavra);
				}
			}
			else{
				fputc(c, novo);
				c = fgetc(arq);
			}
		}
		fclose(arq);
		fclose(novo);
	}
}

//Exercicio 21
bool validarPascal(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	char palavra[TAMLINHA];
	int c, i, abertos=0;
	bool certo=false;
	if(arq != NULL){
		certo = true;
		c = fgetc(arq);
		while(c != EOF && certo){
			if(ehLetra(c)){
				i=0;
				while(ehLetra(c) && i<TAMLINHA-1){
					palavra[i++] = c;
					c = fgetc(arq);
				}
				palavra[i] = '\0';
				if(stricmp(palavra, "begin") == 0){
					abertos++;
				}
				if(stricmp(palavra, "end") == 0){
					abertos--;
					if(abertos < 0){
						certo = false;
					}
				}
			}
			else{
				c = fgetc(arq);
			}
		}
		if(abertos != 0){
			certo = false;
		}
		fclose(arq);
	}
	return certo;
}

//Exercicio 22 - uma linha por aluno: nome;nota1;nota2;faltas;media
void cadastrarAlunos(char nomeArq[100]){
	FILE *arq = fopen(nomeArq, "w");
	char nome[50];
	float nota1, nota2, faltas;
	printf("Nome (vazio para sair): ");
	gets(nome);
	while(strcmp(nome, "\0") != 0){
		printf("Notas 1 e 2: ");
		scanf("%f %f", &nota1, &nota2);
		printf("Porcentagem de faltas: ");
		scanf("%f", &faltas);
		fprintf(arq, "%s;%.2f;%.2f;%.2f;%.2f\n", nome, nota1, nota2, faltas, (nota1+nota2)/2);
		printf("Nome (vazio para sair): ");
		fflush(stdin);
		gets(nome);
	}
	fclose(arq);
}

//Exercicio 23
void situacaoAlunos(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	char nome[50];
	float nota1, nota2, faltas, media, soma=0;
	int cont=0;
	if(arq != NULL){
		while(fscanf(arq, "%49[^;];%f;%f;%f;%f\n", nome, &nota1, &nota2, &faltas, &media) == 5){
			printf("%s   Media: %.2f   Frequencia: %.2f%%   ", nome, media, 100-faltas);
			if(media >= 6 && 100-faltas >= 75){
				printf("APROVADO\n");
			}
			else{
				printf("REPROVADO\n");
			}
			soma += media;
			cont++;
		}
		if(cont > 0){
			printf("Media geral da turma: %.2f\n", soma/cont);
		}
		fclose(arq);
	}
}

//Exercicio 24 - mostra uma pagina a partir da linha inicio
void exibirPagina(FILE *arq, int inicio, int total){
	char linha[TAMLINHA];
	int num=0;
	fseek(arq, 0, 0);
	system("cls");
	while(num < inicio+PAGINA && fgets(linha, TAMLINHA, arq) != NULL){
		if(num >= inicio){
			printf("%d | %s", num+1, linha);
		}
		num++;
	}
	printf("\n--- linha %d de %d --- Home, End, Page Up, Page Down, ESC sai\n", inicio+1, total);
}

void visualizador(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "r");
	char linha[TAMLINHA];
	int total=0, inicio=0, ultima, tecla;
	if(arq != NULL){
		while(fgets(linha, TAMLINHA, arq) != NULL){
			total++;
		}
		ultima = total-PAGINA;
		if(ultima < 0){
			ultima = 0;
		}
		do{
			exibirPagina(arq, inicio, total);
			tecla = getch();
			if(tecla == 0 || tecla == 224){ //tecla especial manda dois codigos
				tecla = getch();
				switch(tecla){
					case 71:{ //Home
						inicio = 0;
						break;
					}
					case 79:{ //End
						inicio = ultima;
						break;
					}
					case 73:{ //Page Up
						inicio -= PAGINA;
						if(inicio < 0){
							inicio = 0;
						}
						break;
					}
					case 81:{ //Page Down
						inicio += PAGINA;
						if(inicio > ultima){
							inicio = ultima;
						}
						break;
					}
				}
				tecla = 0;
			}
		}while(tecla != 27);
		fclose(arq);
	}
}

//troca o caractere que acabou de ser lido, no mesmo arquivo
void regravar(FILE *arq, int c){
	fseek(arq, -1, 1);
	fputc(c, arq);
	fseek(arq, 0, 1); //precisa do fseek entre gravar e ler
}

//Exercicio 25
void maiusculoMesmo(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "rb+");
	int c;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			if(c != toupper(c)){
				regravar(arq, toupper(c));
			}
			c = fgetc(arq);
		}
		fclose(arq);
	}
}

//Exercicio 26
void iniciaisMesmo(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "rb+");
	int c, anterior=' ';
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			if(!ehLetra(anterior) && c != toupper(c)){
				regravar(arq, toupper(c));
			}
			anterior = c;
			c = fgetc(arq);
		}
		fclose(arq);
	}
}

//Exercicio 27 - mesma tecnica do 7
void criptografarMesmo(char nomeArq[100], int sinal){
	FILE *arq = abrir(nomeArq, "rb+");
	int c, pos=0;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			regravar(arq, codificar(c, pos, sinal));
			pos++;
			c = fgetc(arq);
		}
		fclose(arq);
	}
}

//Exercicio 28
void trocarVogaisMesmo(char nomeArq[100]){
	FILE *arq = abrir(nomeArq, "rb+");
	int c;
	if(arq != NULL){
		c = fgetc(arq);
		while(!feof(arq)){
			if(ehVogal(c)){
				regravar(arq, '@');
			}
			c = fgetc(arq);
		}
		fclose(arq);
	}
}
