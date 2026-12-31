struct TpVenda{
	int codigo_vendedor;
	char nome_vendedor[50];
	float valor_venda;
	int mes;
};

//Exercicio 2 - so cria se ainda nao existe, para nao perder os dados
void criarArquivo(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "ab");
	fclose(arq);
}

//procura pelo codigo e pelo mes, devolve a posicao do registro ou -1
int buscaExaustiva(FILE *arq, int codigo, int mes){
	TpVenda venda;
	int pos=0;
	bool achou=false;
	
	fseek(arq, 0, 0);
	fread(&venda, sizeof(TpVenda), 1, arq);
	while(!feof(arq) && !achou){
		if(venda.codigo_vendedor == codigo && venda.mes == mes){
			achou = true;
		}
		else{
			pos++;
			fread(&venda, sizeof(TpVenda), 1, arq);
		}
	}
	if(achou){
		return pos;
	}
	else{
		return -1;
	}
}

void lerCodigoMes(int &codigo, int &mes){
	printf("Codigo do vendedor: ");
	scanf("%d", &codigo);
	do{
		printf("Mes (1 a 12): ");
		scanf("%d", &mes);
	}while(mes<1 || mes>12);
}

//Exercicio 3 - nao aceita o mesmo codigo no mesmo mes
void incluir(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb+");
	TpVenda venda;
	
	lerCodigoMes(venda.codigo_vendedor, venda.mes);
	if(buscaExaustiva(arq, venda.codigo_vendedor, venda.mes) != -1){
		printf("Esse vendedor ja tem venda nesse mes\n");
	}
	else{
		printf("Nome: ");
		fflush(stdin);
		gets(venda.nome_vendedor);
		printf("Valor da venda: ");
		scanf("%f", &venda.valor_venda);
		fseek(arq, 0, 2);
		fwrite(&venda, sizeof(TpVenda), 1, arq);
		printf("Venda incluida\n");
	}
	fclose(arq);
}

//Exercicio 4
void alterar(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb+");
	TpVenda venda;
	int codigo, mes, pos;
	
	lerCodigoMes(codigo, mes);
	pos = buscaExaustiva(arq, codigo, mes);
	if(pos == -1){
		printf("Venda nao encontrada\n");
	}
	else{
		fseek(arq, pos*sizeof(TpVenda), 0);
		fread(&venda, sizeof(TpVenda), 1, arq);
		printf("%s - valor atual: %.2f\n", venda.nome_vendedor, venda.valor_venda);
		printf("Valor novo: ");
		scanf("%f", &venda.valor_venda);
		fseek(arq, pos*sizeof(TpVenda), 0);
		fwrite(&venda, sizeof(TpVenda), 1, arq);
		printf("Venda alterada\n");
	}
	fclose(arq);
}

//Exercicio 5 - exclusao fisica, tira todas as vendas do vendedor
void excluir(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb");
	FILE *novo = fopen("Novo.dat", "wb");
	TpVenda venda;
	int codigo, cont=0;
	
	printf("Codigo do vendedor: ");
	scanf("%d", &codigo);
	fread(&venda, sizeof(TpVenda), 1, arq);
	while(!feof(arq)){
		if(venda.codigo_vendedor == codigo){
			cont++;
		}
		else{
			fwrite(&venda, sizeof(TpVenda), 1, novo);
		}
		fread(&venda, sizeof(TpVenda), 1, arq);
	}
	fclose(arq);
	fclose(novo);
	remove(nomeArq);
	rename("Novo.dat", nomeArq);
	
	if(cont == 0){
		printf("Vendedor nao encontrado\n");
	}
	else{
		printf("Vendedor excluido, %d registro(s)\n", cont);
	}
}

//Exercicio 6
void maiorVendedor(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb");
	TpVenda venda, maior;
	int mes;
	bool achou=false;
	
	printf("Mes: ");
	scanf("%d", &mes);
	fread(&venda, sizeof(TpVenda), 1, arq);
	while(!feof(arq)){
		if(venda.mes == mes){
			if(!achou || venda.valor_venda > maior.valor_venda){
				maior = venda;
				achou = true;
			}
		}
		fread(&venda, sizeof(TpVenda), 1, arq);
	}
	fclose(arq);
	
	if(achou){
		printf("Quem mais vendeu: %d - %s (R$ %.2f)\n", maior.codigo_vendedor, maior.nome_vendedor, maior.valor_venda);
	}
	else{
		printf("Nenhuma venda nesse mes\n");
	}
}

void exibir(char nomeArq[50]){
	FILE *arq = fopen(nomeArq, "rb");
	TpVenda venda;
	
	fread(&venda, sizeof(TpVenda), 1, arq);
	while(!feof(arq)){
		printf("Codigo: %d | Nome: %s | Mes: %d | Valor: %.2f\n", venda.codigo_vendedor, venda.nome_vendedor, venda.mes, venda.valor_venda);
		fread(&venda, sizeof(TpVenda), 1, arq);
	}
	fclose(arq);
}
