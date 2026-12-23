#ifndef DATABASE_H
#define DATABASE_H
#define MAX_RECORDS 100

typedef struct {
    int num;              
    char punkt_otb[30];   
    int h_otb, m_otb;     
    char punkt_prib[30];  
    int h_prib, m_prib;   
} train_t;

 // вычисляет время поезда в пути в минутах.
int trip_time(const train_t *t);
// сравнивает две строки посимвольно
int compare_strings(const char *s1, const char *s2);
// выводит информацию об одной записи
void print_record(const train_t *t);
// выводит все записи массива 
void print_records(const train_t *trains, int n);
// изменяет выбранное поле указанной записи в массиве
void edit_record(train_t *trains, int n, int index);
// ищет запись в массиве по выбранному полю
train_t *search_record(train_t *trains, int n, int field);

// сравнивает два поезда по номеру для qsort()
int cmp_num(const void *a, const void *b);
// сравнивает два поезда по пункту отбытия для qsort()
int cmp_otb(const void *a, const void *b);
// сравнивает два поезда по пункту прибытия для qsort()
int cmp_prib(const void *a, const void *b);
// сравнивает два поезда по времени в пути для qsort()
int cmp_time(const void *a, const void *b);
// сортирует массив записей по выбранному полю с помощью qsort()
void sort_records(train_t *trains, int n, int field);

// загружает записи о поездах из текстового файла в массив
int input_file(const char *filename, train_t *trains);
// сохраняет текущий массив записей в новый текстовый файл
int output_file(const char *filename, const train_t *trains, int n);
#endif
