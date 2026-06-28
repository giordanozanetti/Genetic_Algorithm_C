//clear; gcc vrp2-5.c -O3 -DDEBUG -lm -o vrp2-5 && ./vrp2-5
//clear; gcc vrp2-5.c -O3 -lm -o vrp2-5 && ./vrp2-5

//./vrp2-6 > resultado.txt; t=`grep "^#" resultado.txt | tail -n 1 | cut -d " " -f 3`; grep -vi "#" resultado.txt | gnuplot -p -e  "set title '$t'; plot '-' using 1:2:3 with lines lc variable notitle"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include <sys/time.h>

#define prand() (rand()/((float)RAND_MAX+1.0))
#define sqr(v) ((v)*(v))
#define hyp(x, y) (sqrtf(sqr(x)+sqr(y)))

#define irand1(i, f, t) { t = 2+(rand()%(tamanho_rota-1)); i = rand()%(tamanho_rota-t+1); f = i+t-1; }
#define irand2(i, f, n) { i = rand()%n; f = (i+1+(rand()%(n-1)))%n; }

#define MAX_X 500
#define MAX_Y 500

struct ponto { int x, y; } *pontos, deposito = { MAX_X/2, MAX_Y/2 };

struct individuo { float fitness; int *rota; } filho, *melhores;

////////////////////////////////////////////////////////////////////////////////

int quantidade_veiculos = 3;
int quantidade_pontos = 150;
int quantidade_individuos = 500;
int quantidade_geracoes = 100;
float fitness_melhor = FLT_MAX;
int geracao_sem_melhorar = 0;
float probabilidade_cruzamento = 0.25;
float probabilidade_mutacao1 = 0.5;
float probabilidade_mutacao2 = 1.0;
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

int geracao = 0;

int main()
{	{	struct timeval tv;
		gettimeofday(&tv, NULL);
		srand(tv.tv_usec);
	}

	tamanho_rota = quantidade_pontos+quantidade_veiculos-1;

	int individuo1, individuo2, gene1, gene2, tmp, quantidade_filhos, *tmp_rota, indice, inicio, fim, gene_filho;
	float distancia;
	pontos = (struct ponto*)malloc(tamanho_rota*sizeof(struct ponto));
	#ifdef PALE
		for (gene1 = 0; (gene1 < quantidade_pontos); gene1++)
		{	pontos[gene1].x = (int)(prand()*MAX_X);
			pontos[gene1].y = (int)(prand()*MAX_Y);
		}
		for (; (gene1 < tamanho_rota); gene1++) pontos[gene1] = deposito;
	#else
		FILE *arquivo = fopen("pontos.txt", "r");

		for (gene1 = 0; (gene1 < tamanho_rota); gene1++) fscanf(arquivo, "%d %d", &(pontos[gene1].x), &(pontos[gene1].y));

		fclose(arquivo);
	#endif

	filho.rota = (int*)malloc(tamanho_rota*sizeof(int));

	melhores = (struct individuo *)malloc(elitismo*sizeof(struct individuo));
	for (individuo1 = 0; (individuo1 < elitismo); individuo1++)
	{	melhores[individuo1].rota = (int *)malloc(tamanho_rota*sizeof(int));

		for (gene1 = 0; (gene1 < tamanho_rota); gene1++) melhores[individuo1].rota[gene1] = gene1;
		for (gene1 = 0; (gene1 < tamanho_rota); gene1++)
		{	gene2 = rand()%tamanho_rota;

			tmp = melhores[individuo1].rota[gene1];
			melhores[individuo1].rota[gene1] = melhores[individuo1].rota[gene2];
			melhores[individuo1].rota[gene2] = tmp;
		}
		melhores[individuo1].fitness = fitness(melhores[individuo1].rota);
	}

	for (geracao = 1, geracao_sem_melhorar = 0; (geracao_sem_melhorar <= quantidade_geracoes); geracao++, geracao_sem_melhorar++)
	{   for (quantidade_filhos = 0; (quantidade_filhos < quantidade_individuos); quantidade_filhos++)
		{	irand2(individuo1, individuo2, elitismo)

			if (prand() < probabilidade_cruzamento)
			{	int gene_melhores[individuo2];
				char lookup[tamanho_rota];

				irand1(inicio, fim, tmp)

				for (gene_filho = 0; (gene_filho < tamanho_rota); gene_filho++) 
				{	filho.rota[gene_filho] = ((gene_filho >= inicio) && (gene_filho <= fim)) ? melhores[individuo1].rota[gene_filho] : -1;
					lookup[melhores[individuo1].rota[gene_filho]] = ((gene_filho >= inicio) && (gene_filho <= fim));
				}

				gene_filho = (inicio == 0) ? fim+1 : 0; 
				for (gene_melhores[individuo2] = 0; (gene_melhores[individuo2] < tamanho_rota); gene_melhores[individuo2]++)
				{	if (!lookup[melhores[individuo2].rota[gene_melhores[individuo2]]])
					{	filho.rota[gene_filho] = melhores[individuo2].rota[gene_melhores[individuo2]];
						gene_filho += 1+((gene_filho == inicio-1) ? fim-inicio+1 : 0);
					}
				}
				

			}
			else
			{	memcpy(filho.rota, melhores[individuo1].rota, tamanho_rota*sizeof(int));
				if (prand() < probabilidade_mutacao1)
				{	irand1(inicio, fim, tmp)

					for (; (inicio < fim); inicio++, fim--)
					{	tmp = filho.rota[inicio];
						filho.rota[inicio] = filho.rota[fim];
						filho.rota[fim] = tmp;
					}

					if (mutacao_exclusiva) goto fim;
				}

				if (prand() < probabilidade_mutacao2)
				{	irand2(inicio, fim, tamanho_rota)

					tmp = filho.rota[inicio];
					if (prand() < 0.5)
					{	for (indice = inicio; (indice < tamanho_rota-1); indice++) filho.rota[indice] = filho.rota[indice+1];
						for (indice = tamanho_rota-1; (indice > fim); indice--) filho.rota[indice] = filho.rota[indice-1];
					}
					else filho.rota[inicio] = filho.rota[fim];
					filho.rota[fim] = tmp;
				}
				fim:
					;
			}
			filho.fitness = fitness(filho.rota);

			if (filho.fitness < melhores[elitismo-1].fitness)
			{	tmp_rota = melhores[elitismo-1].rota;
				for (individuo1 = elitismo-1; ((individuo1 > 0) && (filho.fitness < melhores[individuo1-1].fitness)); individuo1--)
				{	melhores[individuo1].fitness = melhores[individuo1-1].fitness;
					melhores[individuo1].rota = melhores[individuo1-1].rota;
				}
				melhores[individuo1].fitness = filho.fitness;
				melhores[individuo1].rota = filho.rota;
				filho.rota = tmp_rota;
			}
		}
        if(melhores[0].fitness != fitness_melhor)
        {   geracao_sem_melhorar = 0;
            fitness_melhor = melhores[0].fitness;	
        }
		#ifdef DEBUG
			printf("# %d %0.5f\n", geracao, sqrtf(melhores[0].fitness)/quantidade_veiculos);
		#endif
	}

	printf("# %d %0.5f\n", geracao, sqrtf(melhores[0].fitness)/quantidade_veiculos);
	
	struct ponto ultimo = deposito;
	for (gene1 = 0; (gene1 < tamanho_rota); gene1++)
	{	if (melhores[0].rota[gene1] < quantidade_pontos) distancia += hyp(pontos[melhores[0].rota[gene1]].x-ultimo.x, pontos[melhores[0].rota[gene1]].y-ultimo.y);
		else
		{	distancia += hyp(deposito.x-ultimo.x, deposito.y-ultimo.y);
		}
		ultimo = pontos[melhores[0].rota[gene1]];
		
	}
	distancia += hyp(deposito.x-ultimo.x, deposito.y-ultimo.y);
	printf("# distancia: %0.5f\n", distancia);
	tmp = 1;
	printf("%d %d %d\n", deposito.x, deposito.y, tmp);
	for (gene1 = 0; (gene1 < tamanho_rota); gene1++)
	{	if (melhores[0].rota[gene1] >= quantidade_pontos) printf("%d %d %d\n", deposito.x, deposito.y, tmp++);
		else printf("%d %d %d\n", pontos[melhores[0].rota[gene1]].x, pontos[melhores[0].rota[gene1]].y, tmp);
	}
	printf("%d %d %d\n", deposito.x, deposito.y, tmp);

	for (individuo1 = 0; (individuo1 < elitismo); individuo1++) free(melhores[individuo1].rota);
	free(melhores);

	free(filho.rota);

	free(pontos);

	return(0);
}
