#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

#define STR_LEN 100
#define LINE_LEN 256
#define ROAD_LEN 30
#define MAX_ROUTES 50
#define SUFFIX "_addnum"

struct Busroute {
	int number;
	char startroad[ROAD_LEN];
	char stoproad[ROAD_LEN];
	double length;
	int stopcount;
};

void task1(void);
void task2(void);
void task3(void);
void create_out_filename(const char* in_name, const char* add, char* out_name);
double calculate_distance(double length, int stopcount);
void print_route(struct Busroute r, double distance);
void process_routes(struct Busroute routes[], int count, double threshold);
int load_routes(const char* fname, struct Busroute routes[], int max_size);

int main(void) {
	int item = -1;
	int c;

	setlocale(LC_CTYPE, "RUS");

	printf("===================== M E N U =====================\n\n");

	while (item != 0) {
		printf("Выберите задание:\n");
		printf("1 - Среднее арифметическое целых чисел из файла\n");
		printf("2 - Преобразование вещественных чисел (вариант 7)\n");
		printf("3 - Автобусные маршруты из файла (ДЗ)\n");
		printf("0 - Выход\n");
		printf("Пункт меню: ");

		if (scanf("%d", &item) != 1) {
			while ((c = getchar()) != '\n' && c != EOF);
			item = -1;
		}

		switch (item) {
		case 1:
			task1();
			break;
		case 2:
			task2();
			break;
		case 3:
			task3();
			break;
		case 0:
			printf("Работа программы завершена.\n");
			break;
		default:
			printf("Ошибка: выберите пункт от 0 до 3.\n\n");
			break;
		}
	}

	return 0;
}

void task1(void) {
	char fname[STR_LEN];
	FILE* in;
	int x;
	long long sum = 0;
	int n = 0;

	printf("\nВведите имя файла с целыми числами (numbers.txt): ");
	scanf("%99s", fname);

	in = fopen(fname, "r");
	if (in == NULL) {
		printf("Не удалось открыть файл %s\n\n", fname);
		return;
	}

	while (!feof(in)) {
		if (fscanf(in, "%d", &x) != 1) {
			break;
		}
		sum += x;
		n++;
	}

	fclose(in);

	if (n == 0) {
		printf("В файле нет целых чисел.\n\n");
	}
	else {
		printf("Всего чисел: %d\n", n);
		printf("Сумма: %lld\n", sum);
		printf("Среднее арифметическое: %.2lf\n\n", (double)sum / n);
	}
}

void create_out_filename(const char* in_name, const char* add, char* out_name) {
	int len = (int)strlen(in_name);
	int dot_pos = -1;
	int i;
	for (i = len - 1; i >= 0; i--) {
		if (in_name[i] == '\\' || in_name[i] == '/') {
			break;
		}
		if (in_name[i] == '.') {
			dot_pos = i;
			break;
		}
	}
	if (dot_pos != -1) {
		strncpy(out_name, in_name, dot_pos);
		out_name[dot_pos] = '\0';
		strcat(out_name, add);
		strcat(out_name, in_name + dot_pos);
	}
	else {
		strcpy(out_name, in_name);
		strcat(out_name, add);
	}
}

void task2(void) {
	char in_name[STR_LEN];
	char out_name[STR_LEN + 20];
	char line[LINE_LEN];
	FILE* in;
	FILE* out;
	double x;
	double res;
	int pos = 0;
	int i;

	printf("\nВведите имя файла с числами (data.dat): ");
	scanf("%127s", in_name);

	create_out_filename(in_name, SUFFIX, out_name);

	in = fopen(in_name, "r");
	if (in == NULL) {
		printf("Не удалось открыть файл %s\n\n", in_name);
		return;
	}

	out = fopen(out_name, "w");
	if (out == NULL) {
		printf("Не удалось создать файл %s\n\n", out_name);
		fclose(in);
		return;
	}

	while (fgets(line, LINE_LEN, in) != NULL) {
		for (i = 0; line[i] != '\0'; i++) {
			if (line[i] == ',') {
				line[i] = '.';
			}
		}

		if (sscanf(line, "%lf", &x) == 1) {
			pos++;
			res = x + pos;
			fprintf(out, "%g\n", res);
		}
	}

	fclose(in);
	fclose(out);

	printf("Обработано чисел: %d\n", pos);
	printf("Результат записан в файл: %s\n\n", out_name);
}

void task3(void) {
	char fname[STR_LEN];
	struct Busroute routes[MAX_ROUTES];
	double threshold;
	int count;
	int c;

	printf("\nВведите имя файла с маршрутами (routes.txt): ");
	scanf("%127s", fname);

	count = load_routes(fname, routes, MAX_ROUTES);
	if (count < 0) {
		printf("Не удалось открыть файл %s\n\n", fname);
		return;
	}
	if (count == 0) {
		printf("Записи маршрутов в файле не найдены.\n\n");
		return;
	}

	printf("\nЗагружено маршрутов: %d\n", count);
	printf("Введите значение среднего расстояния в км: ");
	if (scanf("%lf", &threshold) != 1) {
		while ((c = getchar()) != '\n' && c != EOF);
		printf("Некорректное число.\n\n");
		return;
	}
	printf("\n");

	process_routes(routes, count, threshold);
	printf("\n");
}

double calculate_distance(double length, int stopcount) {
	if (stopcount <= 1) {
		return 0.0;
	}

	return length / (double)(stopcount - 1);
}

void print_route(struct Busroute r, double distance) {
	printf("  Номер маршрута: %d\n", r.number);
	printf("  Начальная остановка: %s\n", r.startroad);
	printf("  Конечная остановка: %s\n", r.stoproad);
	printf("  Длина маршрута: %.2lf км\n", r.length);
	printf("  Количество остановок: %d\n", r.stopcount);
	printf("  Среднее расстояние между остановками: %.2lf км\n", distance);
}

void process_routes(struct Busroute routes[], int count, double threshold) {
	int i;
	int found = 0;
	double dist;

	printf("--- Все записи маршрутов ---\n");
	for (i = 0; i < count; i++) {
		dist = calculate_distance(routes[i].length, routes[i].stopcount);
		printf("\nМаршрут %d:\n", i + 1);
		print_route(routes[i], dist);
	}

	printf("\n--- Маршруты, где среднее расстояние меньше %.2lf км ---\n", threshold);
	for (i = 0; i < count; i++) {
		dist = calculate_distance(routes[i].length, routes[i].stopcount);

		if (dist < threshold && routes[i].stopcount > 1) {
			printf("\nМаршрут %d:\n", i + 1);
			print_route(routes[i], dist);
			found++;
		}
	}

	if (found == 0) {
		printf("Маршрутов, удовлетворяющих заданному условию, не найдено.\n");
	}
}

int load_routes(const char* fname, struct Busroute routes[], int max_size) {
	FILE* in;
	char line[LINE_LEN];
	int k = 0;
	int i;
	in = fopen(fname, "r");
	if (in == NULL) {
		return -1;
	}
	while (k < max_size && fgets(line, LINE_LEN, in) != NULL) {
		for (i = 0; line[i] != '\0'; i++) {
			if (line[i] == ',') {
				line[i] = '.';
			}
		}
		if (sscanf(line,
			"Номер:%d ; Начало:%29s ; Конец:%29s ; Длина:%lf ; Остановки:%d "  ,
			&routes[k].number,
			routes[k].startroad,
			routes[k].stoproad,
			&routes[k].length,
			&routes[k].stopcount) == 5) {
			k++;
		}
	}
	fclose(in);
	return k;
}