#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include "database.h"
#include <stdlib.h>

void print_menu(void) {
    printf("\nПЕРСОНАЛЬНАЯ БАЗА ДАННЫХ\n");
    printf("1. Загрузить данные из файла\n");
    printf("2. Вывести все записи\n");
    printf("3. Изменить запись\n");
    printf("4. Найти запись\n");
    printf("5. Отсортировать записи\n");
    printf("6. Сохранить данные в новый файл\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}

int main(void) {
    system("chcp 1251");
    setlocale(LC_CTYPE, "RUS");
    train_t trains[MAX_RECORDS];
    int n = 0;
    int choice = -1;
    char fname[100];
    while (choice != 0) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: {
                int loaded;
                printf("Введите имя файла (например, data/example.txt): ");
                scanf("%99s", fname);
                loaded = input_file(fname, trains);
                if (loaded >= 0) {
                    n = loaded;
                    printf("Загружено записей: %d\n", n);
                }
                break;
            }

            case 2:
                if (n == 0) {
                    printf("Данные не загружены.\n");
                } else {
                    print_records(trains, n);
                }
                break;

            case 3: {
                int num;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                print_records(trains, n);
                printf("Введите номер записи (1..%d): ", n);
                scanf("%d", &num);
                if (num < 1 || num > n) {
                    printf("Ошибка: такой записи не существует.\n");
                } else {
                    edit_record(trains, n, num - 1);
                }
                break;
            }

            case 4: {
                int field;
                train_t *found;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Поиск по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Пункт отбытия\n");
                printf("3. Пункт прибытия\n");
                printf("Ваш выбор: ");
                scanf("%d", &field);

                found = search_record(trains, n, field);
                if (found != NULL) {
                    printf("\nНайдена запись:\n");
                    print_record(found);
                } else {
                    printf("Запись не найдена.\n");
                }
                break;
            }

            case 5: {
                int field;
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Сортировать по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Пункт отбытия\n");
                printf("3. Пункт прибытия\n");
                printf("4. Время в пути\n");
                printf("Ваш выбор: ");
                scanf("%d", &field);
                sort_records(trains, n, field);
                break;
            }

            case 6:
                if (n == 0) {
                    printf("Данные не загружены.\n");
                    break;
                }
                printf("Введите имя нового файла: ");
                scanf("%99s", fname);
                if (output_file(fname, trains, n) == 1) {
                    printf("Данные сохранены в файл %s\n", fname);
                }
                break;

            case 0:
                printf("Работа программы завершена.\n");
                break;

            default:
                printf("Неизвестная команда. Выберите пункт от 0 до 6.\n");
                break;
        }
    }

    return 0;
}
