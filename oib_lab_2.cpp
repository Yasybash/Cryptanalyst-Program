#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <locale.h>
#include <Windows.h>

#define SIZE 1775
#define KolWord 280 //было 300
#define is_znak(c) (( c == '.' || c == ',' || c == '•' || c == '—' || c == '"' || c == '(' || c == ')' || c == '/' || c == ':' || c==';'))

int _K = 0;

struct STACK {
	char stroka[SIZE] = { 0 };
	STACK* Next;
};

STACK* istoria;

void pushSTACK(char* string)
{
	STACK* New=NULL;
	while(New==NULL)
		New = (STACK*)malloc(sizeof(STACK));
	strcpy(New->stroka, string);
	New->Next = istoria;
	istoria = New;
}
void popSTACK()
{
	if (istoria == NULL) return;
	STACK* Old = istoria;
	istoria = istoria->Next;
	free(Old);
}

void schot_chastoty(char* vhod, int* chast, int lenV)
{
	for (int i = 0, k = 0, j = 0; i < lenV; i++) //подсчёт частоты встречаемости букв (соответственно под буквами)
	{
		if (vhod[i] == ' ') chast[j] = -1;

		else
		{
			for (k = 0; k < lenV; k++)
			{
				if (vhod[k] == vhod[i]) chast[j]++;
			}
		}
		j++;
	}
}
void vstavki_sort(char* vhod, int* chast, int N) //сортировка вставками чисел и букв
{
	short i, j, x;
	char y;

	for (i = 1; i < N; i++)
	{
		y = vhod[i];
		x = chast[i];
		for (j = i - 1; (j >= 0) && (chast[j] < x); j--)
		{
			chast[j + 1] = chast[j];
			vhod[j + 1] = vhod[j];
		}
		chast[j + 1] = x;
		vhod[j + 1] = y;
	}
}
void vyvod_zamen(char* vhod, int* chast, int lenV, int N, char* COPY)
{
	char ch[] = "оеаинтсрвлкмдпуяыьгзбчйхжшюцщэфъ";
	
	float dolya;
	int kol = 0;
	for (int i = 0; i < lenV; i++) if ((COPY[i] >= -64 && COPY[i] <= -33) || (COPY[i] >= 'A' && COPY[i] <= 'Z')) kol++; //кол-во букв

	for (int i = 0, k = 0; i < N; i++)
	{
		if (vhod[i] == 'ё') continue;
		else
		{
			if (chast[i] != -1 && vhod[i] != -7)
			{
				printf("%c=", vhod[i]);
				printf("%c ", ch[k]);
				dolya = (((float)chast[i]) / ((float)kol)) * 100;
				printf("(Частота %0.2f%%)\n", dolya);
				k++;
			}
		}
	}
}
void index_i_kol(int* kolvo, int* pom, int lenV, char* Nov2)
{
	for (int i = 0; i < KolWord; i++) pom[i] = -1;
	int i = 0, k = 0;
	for (; i < lenV; k++, i++) //определения порядка и кол-ва
	{

		if ((is_znak(Nov2[i]) || Nov2[i] == '\n'))
		{
			while ((is_znak(Nov2[i]) || Nov2[i] == '\n' || Nov2[i] == ' ')) i++;
		}

		pom[k] = i;

		for (; Nov2[i] != ' ' && Nov2[i] != '\n' && i < lenV; i++)
		{
			if (is_znak(Nov2[i]))
			{
				if (Nov2[i + 1] == 'К' && Nov2[i + 2] == '.')
				{
					kolvo[k] += 3;
					i += 3;
				}
				continue;
			}

			kolvo[k]++;
		}
	}
}
void bubble_sort(int* kolvo, int* pom, int razm) //сортировка пузырьком
{

	if (razm == 0) for (; kolvo[razm] != 0; razm++); //считаем рамзер массива

	for (int i = 0; i < razm; i++)
	{
		for (int j = (razm - 1); j > i; j--)
		{
			if (kolvo[j - 1] < kolvo[j])
			{
				int temp = kolvo[j - 1];
				int tim = pom[j - 1];
				kolvo[j - 1] = kolvo[j];
				pom[j - 1] = pom[j];
				kolvo[j] = temp;
				pom[j] = tim;
			}
		}
	}
}
void vyvod_rass_dlin_slov(int* pom, int* kolvo, char* Nov2) //вывод по количеству букв
{
	for (int i = 0; pom[i] != -1; i++) //вывод рассортированных слов 
	{
		for (int j = pom[i], k = 0; k < kolvo[i]; k++, j++) printf("%c", Nov2[j]);
		printf("\n");
	}
}
void auto_zamena(char* auto_text, char* no_repeat_cpy, char* COPY)
{
	char ch_1[] = "ОЕАИНТСРВЛКМДПУЯЫЬГЗБЧЙХЖШЮЦЩЭФЪ";

	for (int i = 0, j = 0; ch_1[i] != '\0'; i++, j++)
		for (int k = 0; COPY[k] != '\0'; k++)
		{
			if (no_repeat_cpy[j] == 'ё') j++;
			printf("%c", no_repeat_cpy[j]);
			if (COPY[k] == no_repeat_cpy[j]) auto_text[k] = ch_1[i];
		}
}
void ruchnaya_zamena(char* COPY, int lenV, char* no_repeat_cpy, char* auto_text)
{
	char zamena, ishod;
	char kopia[SIZE];
	strcpy(kopia, istoria->stroka);

	while (1)
	{
		scanf("%c-%c", &ishod, &zamena);

		if (ishod == '0')
		{
			fgetc(stdin);
			break;
		}

		_K++;

		if (ishod == '*')
		{
			int step = zamena - 48;
			if (step > _K)
			{
				printf("Слишком много шагов\n");
				continue;
			}
			printf("Возврат на пункт %d\n", (_K - step - 1));
			STACK* trav = istoria;

			for (; step != 0; step--) trav = trav->Next;
			printf("%d) ", _K);
			puts(trav->stroka);
			pushSTACK(trav->stroka);
			strcpy(kopia, trav->stroka);
			fgetc(stdin);
		}

		if (ishod == '@')
		{
			pushSTACK(auto_text);
			printf("%d) ", _K);
			puts(auto_text);
			strcpy(kopia, auto_text);
			fgetc(stdin);
		}

		if (ishod != '@' && ishod != '*')
		{
			printf("%d) ", _K);
			for (int i = 0; i < lenV; i++)
			{
				if (ishod == kopia[i])
					kopia[i] = zamena;
				printf("%c", kopia[i]);
			}
			pushSTACK(kopia);
			printf("\n");
			fgetc(stdin);
		}
	}
	strcpy(COPY, kopia);
}
void sort_po_rasshifr(char* COPY, int lenV)
{
	int kolvo_ne_rassh_bukv[SIZE] = { 0 };
	int k = 0;
	int poryadok[SIZE] = { 0 };

	for (int i = 0; i < lenV; k++, i++)
	{
		/*if ((is_znak(COPY[i]) || COPY[i] == '\n'))
		{
			while ((is_znak(COPY[i]) || COPY[i] == '\n' || COPY[i] == ' ')) i++;
		}*/
		if ((is_znak(COPY[i]) || COPY[i] == '\n' || COPY[i] == ' '))
		{
			while ((is_znak(COPY[i]) || COPY[i] == '\n' || COPY[i] == ' ')) i++;

		}
		poryadok[k] = i;

		for (; COPY[i] != ' ' && COPY[i] != '\n' && i < lenV; i++)
		{
			if ((COPY[i] >= -64 && COPY[i] <= -33) || (COPY[i] >= 65 && COPY[i] <= 90))
				kolvo_ne_rassh_bukv[k]++;
		}
	}

	bubble_sort(kolvo_ne_rassh_bukv, poryadok, k);

	for (int i = 0; i < k; i++) //вывод сгруппированных слов
	{
		int kol = poryadok[i];
		for (; COPY[kol] != ' ' && COPY[kol] != '\n' && kol < lenV;)
		{
			if (is_znak(COPY[kol]))
			{
				kol++;
				continue;
			}
			printf("%c", COPY[kol]);
			kol++;
		}

		printf(" (%d)", kolvo_ne_rassh_bukv[i]--);
		printf("\n");
	}
}

void main(void)
{
	setlocale(LC_ALL, "Rus");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	char vhod[SIZE];
	FILE* file = fopen("podobie.txt", "r+");

	char c;
	int n = 0;
	try {
		while ((c = fgetc(file)) != EOF)
		{
			vhod[n] = c;
			n++;
		}
		fclose(file);
	}
	catch (...) {
		abort();
	}
	vhod[n] = '\0';
	int lenV = strlen(vhod);

	char COPY[SIZE]; //та же строка 1, "неизменная"
	strcpy(COPY, vhod);
	char no_repeat_cpy[SIZE] = { 0 };


	if (vhod[lenV - 1] == '\n') vhod[--lenV] = '\0';

	int chast[SIZE] = { 0 }; //массив для сохранения частоты

	schot_chastoty(vhod, chast, lenV);

	int N;
	for (N = 0; chast[N] != 0; N++);

	for (int i = 0; i < lenV; i++) //избавление от повторения и пробела
	{
		char simv = vhod[i];
		for (int j = i + 1; j < lenV; j++)
		{
			if (vhod[j] == simv) vhod[j] = -7;
			if (is_znak(vhod[j]) || vhod[j] == ' ' || vhod[j] == '\n') vhod[j] = -7;
		}
	}


	vstavki_sort(vhod, chast, N);

	printf("Приветствую Вас! Текст успешно считан, и Вы можете приступать к работе.\n");
	printf("---------------------------------------------\nВведите одну из следующих команд:\n1 - частота и вывод замен\n2 - группировка по кол-ву букв\n3 - замена букв (в том числе автоматическая)\n4 - группировка по кол-ву нерассшифрованных\n5 - выход\n? - справка\n---------------------------------------------\n");
	char interfeis = 9;
	for (int i = 0, k = 0; vhod[i] != '\0'; i++) //копирование vhod без повторяющихся символов и пробелов
	{
		if (vhod[i] != -7)
		{
			no_repeat_cpy[k] = vhod[i];
			k++;
		}
	}

	char auto_text[SIZE];
	strcpy(auto_text, COPY);
	auto_zamena(auto_text, no_repeat_cpy, COPY);
	//
	pushSTACK(COPY);

	while (interfeis != '5')
	{
		printf("Команда: ");
		scanf("%c", &interfeis);
		fgetc(stdin);

		if (interfeis == '?')
		{
			printf("---------------------------------------------\nВведите одну из следующих команд:\n1 - частота и вывод замен\n2 - группировка по кол-ву букв\n3 - замена букв (в том числе автоматическая)\n4 - группировка по кол-ву нерассшифрованных\n5 - выход\n? - справка\n---------------------------------------------\n");
		}

		else if (interfeis == '1')
		{
			puts(COPY);
			vyvod_zamen(vhod, chast, lenV, N, COPY);
		}


		else if (interfeis == '2')
		{
			int kolvo[KolWord] = { 0 }; //кол-во букв в слове
			int pom[KolWord]; //индексы первых букв слов

			index_i_kol(kolvo, pom, lenV, COPY); //

			bubble_sort(kolvo, pom, 0); //после: по убыванию по кол-ву букв (в соответствии с индексом первой буквы)

			vyvod_rass_dlin_slov(pom, kolvo, COPY);
		}

		else if (interfeis == '3')
		{
			ruchnaya_zamena(COPY, lenV, no_repeat_cpy, auto_text);
		}

		else if (interfeis == '4')
		{
			sort_po_rasshifr(COPY, lenV);
		}

		else if (interfeis == '5')
		{
			printf("Выход из программы");
		}

		else
			printf("Некорректная команда\n");
	}
}
