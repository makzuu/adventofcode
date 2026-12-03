/*
 * gcc -ansi main.c && ./a.out < input
 *
 */

#include <stdio.h>

#define MAXLINE		10
#define MAX_ID_N	500

int getline(char line[], int limit);
int str_len(char s[]);
int atoi(char s[]);
void add(int value, int id[], int count[], int limit);
void sort(int id[], int count[], int size);
void debug(int id[], int count[], int size);

main() {
	char line[MAXLINE];
	int i, value;
	int id[MAX_ID_N];
	int count[MAX_ID_N];

	for (i = 0; i < MAX_ID_N; ++i) {
		id[i] = 0;
		count[i] = 0;
	}

	while (getline(line, MAXLINE) > 0) {
		value = atoi(line);
		add(value, id, count, MAX_ID_N);
	}

	sort(id, count, MAX_ID_N);

	printf("%d * %d * %d = %d\n", id[0], id[1], id[2], id[0] * id[1] * id[2]);
}

void debug(int id[], int count[], int size) {
	int i;

	printf("===\n");
	for (i = 0; i < size && id[i] != 0; ++i) {
		printf("[%d]: %d\n", id[i], count[i]);
	}
	printf("===\n");
}

void sort(int id[], int count[], int size) {
	int i, j, tmp;

	for (i = 0; i < size - 1; ++i) {
		for (j = i + 1; j < size; ++j) {
			if (count[j] > count[i]) {
				tmp = count[i];
				count[i] = count[j];
				count[j] = tmp;

				tmp = id[i];
				id[i] = id[j];
				id[j] = tmp;
			}
		}
	}
}

int getline(char line[], int limit) {
	int i, c;

	for (i = 0; i < limit - 1 && (c = getchar()) != EOF && c != '\n'; ++i) {
		line[i] = c;
	}
	line[i] = '\0';

	return i;
}

int str_len(char s[]) {
	int len = 0;

	while (*s != '\0') {
		++len;
		++s;
	}

	return len;
}

int atoi(char s[]) {
	int i, len, value, place;
	len = str_len(s);
	value = 0;
	place = 1;

	for (i = len - 1; i >= 0; --i) {
		value += (s[i] - '0') * place;
		place *= 10;
	}

	return value;
}

void add(int value, int id[], int count[], int limit) {
	int i;

	for (i = 0; i < limit && id[i] != 0; ++i) {
		if (id[i] == value) {
			++count[i];
			break;
		}
	}
	if (i >= limit) {
		printf("add: limite sobrepasado\n");
		return;
	}
	if (id[i] == 0) {
		id[i] = value;
		++count[i];
	}
}

