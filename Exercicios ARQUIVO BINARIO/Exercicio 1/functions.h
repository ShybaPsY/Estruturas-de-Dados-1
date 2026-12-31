struct TpCidade{
	char nome[50];
	int populacao;
};

bool arquivoExiste(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb");
	if(arq == NULL){
		return false;
	}
	else{
		fclose(arq);
		return true;
	}
}

//se o arquivo nao existe, ele e criado
void validarArquivo(char nomeArq[50]){
	FILE *arq;
	if(arquivoExiste(nomeArq)){
		printf("O arquivo %s existe\n", nomeArq);
	}
	else{
		printf("O arquivo %s nao existe, criando...\n", nomeArq);
		arq = fopen(nomeArq, "wb");
		fclose(arq);
	}
}

//devolve a posicao do registro ou -1
int buscaExaustiva(char nomeArq[50], char nome[50]){
	FILE *arq = fopen(nomeArq, "rb");
	TpCidade cidade;
	int pos=0;
	bool achou=false;
	
	if(arq != NULL){
		fread(&cidade, sizeof(TpCidade), 1, arq);
		while(!feof(arq) && !achou){
			if(stricmp(cidade.nome, nome) == 0){
				achou = true;
			}
			else{
				pos++;
				fread(&cidade, sizeof(TpCidade), 1, arq);
			}
		}
		fclose(arq);
	}
	if(achou){
		return pos;
	}
	else{
		return -1;
	}
}

void cadastrar(char nomeArq[50]){
	FILE *arq;
	TpCidade cidade;
	
	printf("Nome da cidade (vazio para sair): ");
	fflush(stdin);
	gets(cidade.nome);
	while(strcmp(cidade.nome, "\0") != 0){
		if(buscaExaustiva(nomeArq, cidade.nome) != -1){
			printf("Cidade ja cadastrada\n");
		}
		else{
			printf("Populacao: ");
			scanf("%d", &cidade.populacao);
			arq = fopen(nomeArq, "ab");
			fwrite(&cidade, sizeof(TpCidade), 1, arq);
			fclose(arq);
			printf("Cidade cadastrada\n");
		}
		printf("\nNome da cidade (vazio para sair): ");
		fflush(stdin);
		gets(cidade.nome);
	}
}

void consultar(char nomeArq[50], char nome[50]){
	FILE *arq;
	TpCidade cidade;
	int pos = buscaExaustiva(nomeArq, nome);
	
	if(pos == -1){
		printf("Cidade nao encontrada\n");
	}
	else{
		arq = fopen(nomeArq, "rb");
		fseek(arq, pos*sizeof(TpCidade), 0);
		fread(&cidade, sizeof(TpCidade), 1, arq);
		printf("Populacao de %s: %d\n", cidade.nome, cidade.populacao);
		fclose(arq);
	}
}

//op 'N' = pelo nome crescente, op 'P' = pela populacao decrescente
void ordenar(char nomeArq[50], char op){
	FILE *arq = fopen(nomeArq, "rb+");
	TpCidade a, b;
	int i, j, qtde;
	
	if(arq == NULL){
		printf("O arquivo nao existe\n");
	}
	else{
		fseek(arq, 0, 2);
		qtde = ftell(arq)/sizeof(TpCidade);
		for(i=0; i<qtde-1; i++){
			for(j=i+1; j<qtde; j++){
				fseek(arq, i*sizeof(TpCidade), 0);
				fread(&a, sizeof(TpCidade), 1, arq);
				fseek(arq, j*sizeof(TpCidade), 0);
				fread(&b, sizeof(TpCidade), 1, arq);
				if((op == 'N' && stricmp(a.nome, b.nome) > 0) || (op == 'P' && a.populacao < b.populacao)){
					fseek(arq, i*sizeof(TpCidade), 0);
					fwrite(&b, sizeof(TpCidade), 1, arq);
					fseek(arq, j*sizeof(TpCidade), 0);
					fwrite(&a, sizeof(TpCidade), 1, arq);
				}
			}
		}
		fclose(arq);
		printf("Arquivo ordenado\n");
	}
}

void exibir(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb");
	TpCidade cidade;
	
	if(arq == NULL){
		printf("O arquivo nao existe\n");
	}
	else{
		fread(&cidade, sizeof(TpCidade), 1, arq);
		while(!feof(arq)){
			printf("%s - %d\n", cidade.nome, cidade.populacao);
			fread(&cidade, sizeof(TpCidade), 1, arq);
		}
		fclose(arq);
	}
}
