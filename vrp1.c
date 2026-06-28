//gcc vrp1.c -o vrp1 -DDEBUG -lm -O3 -Wall -Wextra && ./vrp1
//gcc vrp1.c -o vrp1 -lm -O3 -Wall -Wextra && time ./vrp1

//r=`./vrp1 | tail -n 1` && echo $r | cut -d ":" -f 2 | tr -d "()" | tr "," "\t" | tr ";" "\n" | gnuplot -p -e "plot '-' with lines title '`echo $r | cut -d ":" -f 1`'"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <sys/time.h>

#define prand() (rand()/((float)RAND_MAX+1.0))
#define sqr(v) ((v)*(v))
#define hyp(x, y) (sqrtf(sqr(x)+sqr(y)))

#define MAX_X 500
#define MAX_Y 500

//struct point { int x, y; } *pts;

struct point { int x, y; } pts[] = {{250, 250}, {250, 250}, {250, 250}, {250, 250}, {275, 270}, {276, 280}, {247, 310}, {217, 316}, {218, 273}, {173, 281}, {185, 188}, {166, 155}, {126, 147}, {124, 151}, {112, 165}, {119, 205}, {83, 231}, {87, 239}, {98, 260}, {91, 324}, {64, 330}, {82, 347}, {131, 339}, {146, 320}, {151, 330}, {140, 384}, {168, 414}, {180, 404}, {184, 400}, {177, 393}, {191, 385}, {186, 369}, {193, 368}, {192, 354}, {215, 339}, {224, 352}, {299, 436}, {339, 411}, {334, 378}, {372, 369}, {373, 356}, {375, 319}, {341, 338}, {340, 341}, {325, 317}, {316, 313}, {347, 291}, {333, 224}, {331, 215}, {351, 249}, {357, 264}, {380, 277}, {401, 301}, {430, 281}, {497, 314}, {483, 347}, {466, 347}, {419, 326}, {404, 343}, {455, 397}, {459, 427}, {496, 394}, {492, 440}, {492, 484}, {474, 474}, {455, 485}, {444, 479}, {422, 450}, {376, 418}, {348, 453}, {373, 473}, {349, 472}, {320, 498}, {297, 466}, {210, 482}, {208, 491}, {183, 493}, {168, 461}, {161, 459}, {148, 486}, {126, 462}, {53, 480}, {20, 451}, {55, 437}, {62, 427}, {77, 406}, {22, 369}, {18, 278}, {37, 285}, {56, 278}, {47, 260}, {26, 229}, {9, 197}, {8, 179}, {15, 125}, {24, 114}, {54, 112}, {7, 81}, {4, 70}, {10, 39}, {48, 47}, {53, 49}, {76, 25}, {103, 48}, {133, 18}, {150, 17}, {176, 1}, {214, 12}, {219, 13}, {223, 3}, {273, 34}, {302, 22}, {309, 30}, {286, 86}, {234, 102}, {228, 70}, {229, 64}, {200, 57}, {150, 69}, {90, 83}, {92, 96}, {109, 117}, {181, 96}, {208, 123}, {243, 130}, {261, 133}, {239, 145}, {234, 152}, {227, 190}, {263, 173}, {306, 147}, {315, 111}, {373, 101}, {356, 33}, {410, 4}, {425, 12}, {456, 7}, {444, 19}, {423, 79}, {474, 87}, {447, 160}, {476, 170}, {476, 184}, {493, 213}, {454, 201}, {354, 164}, {318, 193}, {294, 188}, {293, 216}, {231, 231}, {241, 239}, {250, 250}};

////////////////////////////////////////////////////////////////////////////////

int ngen = 150;
int nger = 1000;

float fitness(int *ind)
{	int gen;
	float fit;

	fit = hyp(pts[ind[ngen-1]].x-pts[ind[0]].x, pts[ind[ngen-1]].y-pts[ind[0]].y);
	for (gen = 1; (gen < ngen); fit += hyp(pts[ind[gen-1]].x-pts[ind[gen]].x, pts[ind[gen-1]].y-pts[ind[gen]].y), gen++);
	return(fit);
}

////////////////////////////////////////////////////////////////////////////////

int colisao(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4)
{	float a, b;

	a = ((x4-x3)*(y1-y3)-(y4-y3)*(x1-x3))/((y4-y3)*(x2-x1)-(x4-x3)*(y2-y1));
	b = ((x2-x1)*(y1-y3)-(y2-y1)*(x1-x3))/((y4-y3)*(x2-x1)-(x4-x3)*(y2-y1));
	return(((a > 0) && (a < 1)) && ((b > 0) && (b < 1)));
}

int main()
{	{	struct timeval tv;
		gettimeofday(&tv, NULL);
		srand(tv.tv_usec);
	}

	int *mind;
	float mfit;

	int *tind;
	float tfit;

	int gen, gen1, gen2;
	int ger;

	int ini1, fim1, ini2, fim2;

	int tmp;

	//pts = (struct point*)malloc(ngen*sizeof(struct point));
	mind = (int*)malloc(ngen*sizeof(int));
	tind = (int*)malloc(ngen*sizeof(int));
	for (gen = 0; (gen < ngen); gen++)
	{	//pts[gen].x = (int)(prand()*MAX_X);
		//pts[gen].y = (int)(prand()*MAX_Y);
		mind[gen] = gen;
	}
	mfit = fitness(mind);

	for (ger = 0; (ger < nger); )
	{	memcpy(tind, mind, ngen*sizeof(int));
		gen1 = rand()%ngen;
		do gen2 = rand()%ngen; while (gen2 == gen1);
		tmp = tind[gen1];
		tind[gen1] = tind[gen2];
		tind[gen2] = tmp;
		if ((tfit = fitness(tind)) < mfit)
		{	memcpy(mind, tind, ngen*sizeof(int));
			mfit = tfit;
			ger = 0;
		}

		memcpy(tind, mind, ngen*sizeof(int));
		gen1 = rand()%ngen;
		do gen2 = rand()%ngen; while (gen2 == gen1);
		if (gen1 > gen2)
		{	tmp = gen1;
			gen1 = gen2;
			gen2 = tmp;
		}
		for (; (gen1 < gen2); gen1++, gen2--)
		{	tmp = tind[gen1];
			tind[gen1] = tind[gen2];
			tind[gen2] = tmp;
		}
		if ((tfit = fitness(tind)) < mfit)
		{	memcpy(mind, tind, ngen*sizeof(int));
			mfit = tfit;
			ger = 0;
		}

		#ifdef DEBUG
			if (ger == 0)
			{	printf("\n%0.3f ", mfit);
			}
		#endif

		ger++;

		#ifdef DEBUG
			printf(".");
		#endif
	}
	#ifdef DEBUG
		printf("\n\n");
	#endif

	#ifdef DEBUG
		printf("2-opt ");
	#endif
	for (gen1 = 0; (gen1 < ngen); gen1++)
	{	for (gen2 = gen1+1; (gen2 < ngen); gen2++)
		{	ini1 = gen1;
			fim1 = (gen1+1)%ngen;
			ini2 = gen2;
			fim2 = (gen2+1)%ngen;
			if (colisao(pts[mind[ini1]].x, pts[mind[ini1]].y, pts[mind[fim1]].x, pts[mind[fim1]].y, pts[mind[ini2]].x, pts[mind[ini2]].y, pts[mind[fim2]].x, pts[mind[fim2]].y))
			{	for(; (fim1 < ini2); fim1++, ini2--)
				{	tmp = mind[fim1];
					mind[fim1] = mind[ini2];
					mind[ini2] = tmp;
				}

				#ifdef DEBUG
					printf(".");
				#endif

				gen1 = 0;
				break;
			}
		}
	}
	#ifdef DEBUG
		printf("\n\n");
	#endif

	printf("%0.3f:", fitness(mind));
	for (gen = 0; (gen < ngen); gen++)
	{	printf("(%d,%d);", pts[mind[gen]].x, pts[mind[gen]].y);
	}
	printf("(%d,%d)\n", pts[mind[0]].x, pts[mind[0]].y);

	free(tind);
	free(mind);
	//free(pts);

	return(0);
}

