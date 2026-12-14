#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "database.h"

int compare_strings(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0' && s1[i] == s2[i]) {
        i++;
    }
    if (s1[i] == '\0' && s2[i] == '\0') return 0;
    if (s1[i] == '\0') return -1;
    if (s2[i] == '\0') return 1;
    if (s1[i] < s2[i]) return -1;
    return 1;
}

int trip_time(const train_t *t) {
    int otb = t->h_otb * 60 + t->m_otb;
    int prib = t->h_prib * 60 + t->m_prib;
    if (prib < otb) {
        prib = prib + 24 * 60;
    }
    return prib - otb;
}

void print_record(const train_t *t) {
    int mins = trip_time(t);
    printf("Поезд %-5d | %-15s (%02d:%02d) -> %-15s (%02d:%02d) | В пути: %2dч %02dм\n",
           t->num, t->punkt_otb, t->h_otb, t->m_otb,
           t->punkt_prib, t->h_prib, t->m_prib,
           mins / 60, mins % 60);
}

void print_records(const train_t *trains, int n) {
    int i;
    printf("\nСписок поездов (всего %d):\n", n);
    printf("--------------------------------------------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%2d) ", i + 1);
        print_record(&trains[i]);
    }
    printf("--------------------------------------------------------------------------------\n");
}

void edit_record(train_t *trains, int n, int index) {
    int field;
    if (index < 0 || index >= n) {
        printf("Ошибка: неверный номер записи.\n");
        return;
    }
    printf("\nТекущая запись:\n");
    print_record(&trains[index]);
    printf("\nЧто изменить?\n");
    printf("1. Номер поезда\n");
    printf("2. Пункт отбытия\n");
    printf("3. Время отбытия\n");
    printf("4. Пункт прибытия\n");
    printf("5. Время прибытия\n");
    printf("Ваш выбор: ");
    scanf("%d", &field);
    switch (field) {
        case 1:
            printf("Новый номер поезда: ");
            scanf("%d", &trains[index].num);
            break;
        case 2:
            printf("Новый пункт отбытия: ");
            scanf("%29s", trains[index].punkt_otb);
            break;
        case 3:
            printf("Новое время отбытия (часы минуты): ");
            scanf("%d %d", &trains[index].h_otb, &trains[index].m_otb);
            break;
        case 4:
            printf("Новый пункт прибытия: ");
            scanf("%29s", trains[index].punkt_prib);
            break;
        case 5:
            printf("Новое время прибытия (часы минуты): ");
            scanf("%d %d", &trains[index].h_prib, &trains[index].m_prib);
            break;
        default:
            printf("Неверный пункт меню.\n");
            return;
    }
    printf("\nОбновлённая запись:\n");
    print_record(&trains[index]);
}

train_t *search_record(train_t *trains, int n, int field) {
    int i, num;
    char city[30];
    if (field == 1) {
        printf("Введите номер поезда: ");
        scanf("%d", &num);
        for (i = 0; i < n; i++) {
            if (trains[i].num == num) {
                return &trains[i];
            }
        }
    } else if (field == 2) {
        printf("Введите пункт отбытия: ");
        scanf("%29s", city);
        for (i = 0; i < n; i++) {
            if (compare_strings(trains[i].punkt_otb, city) == 0) {
                return &trains[i];
            }
        }
    } else if (field == 3) {
        printf("Введите пункт прибытия: ");
        scanf("%29s", city);
        for (i = 0; i < n; i++) {
            if (compare_strings(trains[i].punkt_prib, city) == 0) {
                return &trains[i];
            }
        }
    } else {
        printf("Ошибка: неверное поле поиска.\n");
    }
    return NULL;
}

int cmp_num(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    if (t1->num < t2->num) return -1;
    if (t1->num > t2->num) return 1;
    return 0;
}

int cmp_otb(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    return compare_strings(t1->punkt_otb, t2->punkt_otb);
}

int cmp_prib(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    return compare_strings(t1->punkt_prib, t2->punkt_prib);
}

int cmp_time(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    int d1 = trip_time(t1);
    int d2 = trip_time(t2);
    if (d1 < d2) return -1;
    if (d1 > d2) return 1;
    return 0;
}

void sort_records(train_t *trains, int n, int field) {
    switch (field) {
        case 1:
            qsort(trains, n, sizeof(train_t), cmp_num);
            break;
        case 2:
            qsort(trains, n, sizeof(train_t), cmp_otb);
            break;
        case 3:
            qsort(trains, n, sizeof(train_t), cmp_prib);
            break;
        case 4:
            qsort(trains, n, sizeof(train_t), cmp_time);
            break;
        default:
            printf("Ошибка: неверное поле сортировки.\n");
            return;
    }
    printf("Сортировка выполнена.\n");
    print_records(trains, n);
}

int input_file(const char *filename, train_t *trains) {
    FILE *f = fopen(filename, "rt");
    int n = 0;
    if (f == NULL) {
        printf("Ошибка открытия файла %s\n", filename);
        return -1;
    }
    while (n < MAX_RECORDS &&
           fscanf(f, "%d %29s %d %d %29s %d %d",
                  &trains[n].num,
                  trains[n].punkt_otb, &trains[n].h_otb, &trains[n].m_otb,
                  trains[n].punkt_prib, &trains[n].h_prib, &trains[n].m_prib) == 7) {
        n++;
    }
    fclose(f);
    return n;
}

int output_file(const char *filename, const train_t *trains, int n) {
    FILE *f = fopen(filename, "wt");
    int i;
    if (f == NULL) {
        printf("Ошибка создания файла %s\n", filename);
        return 0;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%d %s %02d %02d %s %02d %02d\n",
                trains[i].num,
                trains[i].punkt_otb, trains[i].h_otb, trains[i].m_otb,
                trains[i].punkt_prib, trains[i].h_prib, trains[i].m_prib);
    }
    fclose(f);
    return 1;
}
