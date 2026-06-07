#ifndef STUDENT_H
#define STUDENT_H

#include <stdint.h>
#include <stddef.h>

#define STUDENT_NAME_MAX       64U
#define STUDENT_TABLE_INIT_CAP 4U

/*
 * Коды ошибок библиотеки.
 *
 * ST_OK                 : операция выполнена успешно.
 * ST_ERR_ALLOC          : не удалось выделить/расширить память.
 * ST_ERR_NOT_FOUND      : запись с указанным id отсутствует в таблице.
 * ST_ERR_EMPTY          : операция неприменима, таблица не содержит записей.
 * ST_ERR_FILE_OPEN      : файл не удалось открыть.
 * ST_ERR_FILE_READ      : файл повреждён или имеет неожиданный формат.
 * ST_ERR_BUFFER_OVERFLOW: выходной буфер вызывающего оказался мал.
 */
typedef enum {
    ST_OK                  = 0,
    ST_ERR_ALLOC           = 1,
    ST_ERR_NOT_FOUND       = 2,
    ST_ERR_EMPTY           = 3,
    ST_ERR_FILE_OPEN       = 4,
    ST_ERR_FILE_READ       = 5,
    ST_ERR_BUFFER_OVERFLOW = 6
} student_err_t;

/*
 * Запись об одном студенте.
 * id        : уникальный числовой идентификатор.
 * last_name : фамилия.
 * first_name: имя.
 * grade     : оценка.
 */
typedef struct {
    uint32_t id;
    char     last_name[STUDENT_NAME_MAX];
    char     first_name[STUDENT_NAME_MAX];
    uint8_t  grade;
} student_t;

/*
 * Динамическая таблица записей студентов.
 * ptr_records: указатель на массив записей в куче.
 * count      : текущее число записей.
 * capacity   : выделенная ёмкость массива.
 */
typedef struct {
    student_t *ptr_records;
    size_t     count;
    size_t     capacity;
} student_table_t;

/* Инициализировать таблицу */
student_err_t student_table_init(student_table_t *ptr_table);

/* Освободить память, занятую таблицей. */
void student_table_free(student_table_t *ptr_table);

/* Добавить запись. */
student_err_t student_table_add(      student_table_t *ptr_table,
                                const student_t       *ptr_student);

/* Удалить запись по id. */
student_err_t student_table_remove(student_table_t *ptr_table,
                                   uint32_t         id);

/* Найти студента по id. */
student_t *student_table_find_by_id(const student_table_t *ptr_table,
                                          uint32_t         id);

/* Найти всех студентов с заданной фамилией. */
student_err_t student_table_find_by_name(const student_table_t *ptr_table,
                                         const char            *ptr_last_name,
                                               student_t       *ptr_out,
                                               size_t           out_capacity,
                                               size_t          *ptr_found_count);

/* Вычислить среднюю оценку по всей таблице. */
student_err_t student_table_avg_grade(const student_table_t *ptr_table,
                                            double          *ptr_avg);

/* Сортировать записи по оценке. */
void student_table_sort_by_grade(student_table_t *ptr_table);

/* Сохранить таблицу в текстовый файл. */
student_err_t student_table_save(const student_table_t *ptr_table,
                                 const char            *ptr_filename);

/* Загрузить таблицу из текстового файла. */
student_err_t student_table_load(      student_table_t *ptr_table,
                                 const char            *ptr_filename);

/* Вывести содержимое таблицы на stdout. */
void student_table_print(const student_table_t *ptr_table);

#endif /* STUDENT_H */
