#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <sys/time.h>

#define prand() (rand()/((float)RAND_MAX+1.0))
#define sqr(v) ((v)*(v))
#define hyp(x, y) (sqrtf(sqr(x)+sqr(y)))

#define MAX_X 500
#define MAX_Y 500

struct ponto { int x, y; } *pontos, deposito = { MAX_X/2, MAX_Y/2 };

struct individuo { float fitness; int *rota; };

////////////////////////////////////////////////////////////////////////////////

int quantidade_veiculos = 3;
int quantidade_pontos = 150;
int quantidade_individuos = 100;
int quantidade_geracoes = 10000;
float probabilidade_sexo = 0.9;
float probabilidade_mutacao1 = 0.5;
float probabilidade_mutacao2 = 1;
int elitismo = 10;
char mutacao_exclusiva = 1;

int tamanho_rota;

float fitness(int *rota)
{	int gene;
	struct ponto ultimo;
	float petala, total;

	ultimo = deposito;
	total = petala = 0;
	for (gene = 0; (gene < tamanho_rota); gene++)
	{	if (rota[gene] < quantidade_pontos) petala += hyp(pontos[rota[gene]].x-ultimo.x, pontos[rota[gene]].y-ultimo.y);
		else
		{	petala += hyp(deposito.x-ultimo.x, deposito.y-ultimo.y);
			total += sqr(petala);
			petala = 0;
		}
		ultimo = pontos[rota[gene]];
	}
	petala += hyp(deposito.x-ultimo.x, deposito.y-ultimo.y);	
	total += sqr(petala);
	return(total);
}

////////////////////////////////////////////////////////////////////////////////

int geracao;

struct individuo filho, *pais, *filhos;

void cruzamento(struct individuo pai, struct individuo mae)
{	int inicio, fim, tmp, gene_mae, gene_filho;

	inicio = rand()%tamanho_rota;
	do fim = rand()%tamanho_rota; while (fim == inicio);
	if (inicio > fim)
	{	tmp = inicio;
		inicio = fim;
		fim = tmp;
	}

	for (gene_filho = 0; (gene_filho < tamanho_rota); gene_filho++) filho.rota[gene_filho] = ((gene_filho >= inicio) && (gene_filho <= fim)) ? pai.rota[gene_filho] : -1;

	gene_filho = (inicio == 0)*(fim+1);
	for (gene_mae = 0; (gene_mae < tamanho_rota); gene_mae++)
	{	for (tmp = 0; ((tmp < tamanho_rota) && (filho.rota[tmp] != mae.rota[gene_mae])); tmp++);
		if (tmp == tamanho_rota)
		{	filho.rota[gene_filho] = mae.rota[gene_mae];
			gene_filho += 1+(gene_filho == inicio-1)*(fim-inicio+1);
		}
	}
}

void mutate() 
{	int inicio, fim, tmp, indice;
	if(prand() < probabilidade_mutacao1)
	{	inicio = rand()%tamanho_rota;
		do fim = rand()%tamanho_rota; while (fim == inicio);
		if (inicio > fim)
		{	tmp = inicio;
			inicio = fim;
			fim = tmp;
		}
		for (; (inicio < fim); inicio++, fim--)
		{	tmp = filho.rota[inicio];
			filho.rota[inicio] = filho.rota[fim];
			filho.rota[fim] = tmp;
		}
		
		if(mutacao_exclusiva) return;
	}

	if(prand() < probabilidade_mutacao2)
	{	if(prand() < 0.5)
		{	inicio = rand()%tamanho_rota; //elemento que vai trocar de posição
			do fim = rand()%tamanho_rota; while (fim == inicio); //posição nova do elemento
			tmp = filho.rota[inicio];
			for(indice = inicio; (indice < tamanho_rota-1); indice++) filho.rota[indice] = filho.rota[indice+1];
			for(indice = tamanho_rota-1; (indice > fim); indice--) filho.rota[indice] = filho.rota[indice-1];
			filho.rota[fim] = tmp;
		}
		else
		{	inicio = rand()%tamanho_rota;
			do fim = rand()%tamanho_rota; while (fim == inicio);
			tmp = filho.rota[inicio];
			filho.rota[inicio] = filho.rota[fim];
			filho.rota[fim] = tmp;
		} 
	}
}

int main()
{	{	struct timeval tv;
		gettimeofday(&tv, NULL);
		srand(tv.tv_usec);
	}

	tamanho_rota = quantidade_pontos+quantidade_veiculos-1;
	
	int individuo1, individuo2, gene1, gene2, tmp, quantidade_filhos;

	pontos = (struct ponto*)malloc(tamanho_rota*sizeof(struct ponto));
	for (gene1 = 0; (gene1 < quantidade_pontos); gene1++)
	{	pontos[gene1].x = (int)(prand()*MAX_X);
		pontos[gene1].y = (int)(prand()*MAX_Y);
	}
	for (; (gene1 < tamanho_rota); gene1++) pontos[gene1] = deposito;
	
	filho.rota = (int*)malloc(tamanho_rota*sizeof(int));

	geracao = 0;
	
	pais = (struct individuo *)malloc(elitismo*sizeof(struct individuo));
	filhos = (struct individuo *)malloc(elitismo*sizeof(struct individuo));
	for (individuo1 = 0; (individuo1 < elitismo); individuo1++)
	{	pais[individuo1].rota = (int *)malloc(tamanho_rota*sizeof(int));
		filhos[individuo1].rota = (int *)malloc(tamanho_rota*sizeof(int));

		for (gene1 = 0; (gene1 < tamanho_rota); gene1++) pais[individuo1].rota[gene1] = gene1;
		for (gene1 = 0; (gene1 < tamanho_rota); gene1++)
		{	do gene2 = rand()%tamanho_rota; while (gene2 == gene1);
			tmp = pais[individuo1].rota[gene1];
			pais[individuo1].rota[gene1] = pais[individuo1].rota[gene2];
			pais[individuo1].rota[gene2] = tmp;
		}
		pais[individuo1].fitness = fitness(pais[individuo1].rota);
	}

	for (geracao = 1; (geracao <= quantidade_geracoes); geracao++)
	{	for (individuo1 = 0; (individuo1 < elitismo); individuo1++)
		{	filhos[individuo1].fitness = pais[individuo1].fitness;
			memcpy(filhos[individuo1].rota, pais[individuo1].rota, tamanho_rota*sizeof(int));
		}
		
		for (quantidade_filhos = 0; (quantidade_filhos < quantidade_individuos); quantidade_filhos++)
		{	individuo1 = rand()%elitismo;
			do individuo2 = rand()%elitismo; while (individuo2 == individuo1);

			if (prand() < probabilidade_sexo)
			{	cruzamento(pais[individuo1], pais[individuo2]);
			}
			else
			{	memcpy(filho.rota, pais[individuo1].rota, tamanho_rota*sizeof(int));
				mutate();
			}
			filho.fitness = fitness(filho.rota);

			if (filho.fitness < filhos[elitismo-1].fitness)
			{	for (individuo1 = elitismo-1; ((individuo1 > 0) && (filho.fitness < filhos[individuo1-1].fitness)); individuo1--)
				{	filhos[individuo1].fitness = filhos[individuo1-1].fitness;
					memcpy(filhos[individuo1].rota, filhos[individuo1-1].rota, tamanho_rota*sizeof(int));
				}
				filhos[individuo1].fitness = filho.fitness;
				memcpy(filhos[individuo1].rota, filho.rota, tamanho_rota*sizeof(int));
			}
		}

		for (individuo1 = 0; (individuo1 < elitismo); individuo1++)
		{	pais[individuo1].fitness = filhos[individuo1].fitness;
			memcpy(pais[individuo1].rota, filhos[individuo1].rota, tamanho_rota*sizeof(int));
		}

		#ifdef DEBUG
			printf("%d %0.5f:(%d,%d);", geracao, (sqrtf(filhos[0].fitness)/quantidade_veiculos), deposito.x, deposito.y);
			// for (gene1 = 0; (gene1 < tamanho_rota); gene1++) printf("(%d,%d);", pontos[filhos[0].rota[gene1]].x, pontos[filhos[0].rota[gene1]].y);
			printf("(%d,%d)\n", deposito.x, deposito.y);
		#endif
	}

	printf("%0.5f:(%d,%d);", (sqrtf(filhos[0].fitness)/quantidade_veiculos), deposito.x, deposito.y);
	for (gene1 = 0; (gene1 < tamanho_rota); gene1++) printf("(%d,%d);", pontos[filhos[0].rota[gene1]].x, pontos[filhos[0].rota[gene1]].y);
	printf("(%d,%d)\n", deposito.x, deposito.y);

	for(individuo1 = 0; (individuo1 < elitismo); individuo1++)
	{	free(pais[individuo1].rota);
		free(filhos[individuo1].rota);
	}

	free(pais);
	free(filhos);

	free(filho.rota);

	free(pontos); 

	return(0);
}
