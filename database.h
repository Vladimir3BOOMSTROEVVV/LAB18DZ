#ifndef DATABASE_H
#define DATABASE_H
#define MAX_RECORDS 100

/* Структура записи «Поезд» (вариант 2 работы 18) */
typedef struct {
    int num;              /* Номер поезда */
    char punkt_otb[30];   /* Пункт отбытия */
    int h_otb, m_otb;     /* Время отбытия (часы, минуты) */
    char punkt_prib[30];  /* Пункт прибытия */
    int h_prib, m_prib;   /* Время прибытия (часы, минуты) */
} train_t;

int trip_time(const train_t *t);
void print_record(const train_t *t);
void print_records(const train_t *trains, int n);
void edit_record(train_t *trains, int n, int index);
train_t *search_record(train_t *trains, int n, int field);

int cmp_num(const void *a, const void *b);
int cmp_otb(const void *a, const void *b);
int cmp_prib(const void *a, const void *b);
int cmp_time(const void *a, const void *b);
void sort_records(train_t *trains, int n, int field);

int input_file(const char *filename, train_t *trains);
int output_file(const char *filename, const train_t *trains, int n);
#endif