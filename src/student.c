#include "student.h"

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define FMT_RECORD_WRITE  "%u %s %s %d\n"
#define FMT_RECORD_READ   "%u %63s %63s %hhu"
#define FMT_RECORD_FIELDS 4
#define FMT_TABLE_HEADER  "%-6s %-20s %-20s %-6s\n"
#define FMT_TABLE_ROW     "%-6u %-20s %-20s %-6d\n"
#define FMT_TABLE_SEP     "----------------------------------------------\n"
#define FMT_COL_ID        "ID"
#define FMT_COL_LAST      "Фамилия"
#define FMT_COL_FIRST     "Имя"
#define FMT_COL_GRADE     "Оценка"

#define FILE_MODE_WRITE   "w"
#define FILE_MODE_READ    "r"

student_err_t student_table_init(student_table_t *ptr_table)
{
    student_err_t result   = ST_OK;
    ptr_table->ptr_records = (student_t *)malloc(STUDENT_TABLE_INIT_CAP * sizeof(student_t));

    if (ptr_table->ptr_records == NULL) {
        ptr_table->count    = 0U;
        ptr_table->capacity = 0U;
        result = ST_ERR_ALLOC;
    } else {
        ptr_table->count    = 0U;
        ptr_table->capacity = STUDENT_TABLE_INIT_CAP;
    }

    return result;
}

void student_table_free(student_table_t *ptr_table)
{
    if (ptr_table != NULL) {
        free(ptr_table->ptr_records);
        ptr_table->ptr_records = NULL;
        ptr_table->count       = 0U;
        ptr_table->capacity    = 0U;
    }
}

/* Удвоить внутренний массив если count == capacity. */
static student_err_t table_grow(student_table_t *ptr_table)
{
    student_err_t result       = ST_OK;
    size_t        new_capacity = ptr_table->capacity * 2U;
    student_t    *ptr_new      = (student_t *)realloc(ptr_table->ptr_records, new_capacity * sizeof(student_t));

    if (ptr_new == NULL) {
        result = ST_ERR_ALLOC;
    } else {
        ptr_table->ptr_records = ptr_new;
        ptr_table->capacity    = new_capacity;
    }

    return result;
}

student_err_t student_table_add(      student_table_t *ptr_table,
                                const student_t       *ptr_student)
{
    student_err_t result = ST_OK;

    if (ptr_table->count == ptr_table->capacity) {
        result = table_grow(ptr_table);
    }

    if (!result) {
        ptr_table->ptr_records[ptr_table->count] = *ptr_student;
        ptr_table->count++;
    }

    return result;
}

student_err_t student_table_remove(student_table_t *ptr_table,
                                   uint32_t         id)
{
    student_err_t result   = ST_ERR_NOT_FOUND;
    size_t        found_at = 0U;
    bool          is_found = false;

    for (size_t ind = 0U; ind < ptr_table->count; ind++) {
        if (!is_found && ptr_table->ptr_records[ind].id == id) {
            found_at = ind;
            is_found = true;
        }
    }

    if (is_found) {
        /* Сдвинуть все записи после найденной на одну позицию влево */
        for (size_t ind = found_at; ind < ptr_table->count - 1U; ind++)
            ptr_table->ptr_records[ind] = ptr_table->ptr_records[ind + 1U];
        ptr_table->count--;
        result = ST_OK;
    }

    return result;
}


student_t *student_table_find_by_id(const student_table_t *ptr_table,
                                          uint32_t         id)
{
    student_t *ptr_found = NULL;

    for (size_t ind = 0U; ind < ptr_table->count; ind++)
        if (!ptr_found && ptr_table->ptr_records[ind].id == id)
            ptr_found = &ptr_table->ptr_records[ind];

    return ptr_found;
}

student_err_t student_table_find_by_name(const student_table_t *ptr_table,
                                         const char            *ptr_last_name,
                                               student_t       *ptr_out,
                                               size_t           out_capacity,
                                               size_t          *ptr_found_count)
{
    student_err_t result = ST_OK;
    *ptr_found_count     = 0U;

    for (size_t ind = 0U; ind < ptr_table->count; ind++) {
        if (!strcmp(ptr_table->ptr_records[ind].last_name, ptr_last_name)) {
            if (*ptr_found_count < out_capacity) {
                ptr_out[*ptr_found_count] = ptr_table->ptr_records[ind];
            } else {
                /* Выходной буфер переполнен — помечаем ошибку, продолжаем счёт */
                result = ST_ERR_BUFFER_OVERFLOW;
            }
            (*ptr_found_count)++;
        }
    }

    return result;
}

student_err_t student_table_avg_grade(const student_table_t *ptr_table,
                                            double          *ptr_avg)
{
    student_err_t result = ST_OK;

    if (!ptr_table->count) {
        result = ST_ERR_EMPTY;
    } else {
        uint64_t sum = 0;
        for (size_t ind = 0U; ind < ptr_table->count; ind++) {
            sum += ptr_table->ptr_records[ind].grade;
        }
        *ptr_avg = (double)sum / (double)ptr_table->count;
    }

    return result;
}

/*
 * Компаратор для qsort: сортировка по оценке по возрастанию.
 * Используется стандартная схема (a - b) с защитой от переполнения.
 */
static int compare_by_grade(const void *ptr_a,
                            const void *ptr_b)
{
    const student_t *ptr_sa = (const student_t *)ptr_a;
    const student_t *ptr_sb = (const student_t *)ptr_b;
    int32_t          result = 0;

    if (ptr_sa->grade < ptr_sb->grade) {
        result = -1;
    } else if (ptr_sa->grade > ptr_sb->grade) {
        result = 1;
    }

    return result;
}

void student_table_sort_by_grade(student_table_t *ptr_table)
{
    if (ptr_table->count) {
        qsort(ptr_table->ptr_records,
              ptr_table->count,
              sizeof(student_t),
              compare_by_grade);
    }
}

student_err_t student_table_save(const student_table_t *ptr_table,
                                 const char            *ptr_filename)
{
    student_err_t result   = ST_OK;
    FILE         *ptr_file = fopen(ptr_filename, FILE_MODE_WRITE);

    if (ptr_file == NULL) {
        result = ST_ERR_FILE_OPEN;
    } else {
        for (size_t ind = 0U; ind < ptr_table->count; ind++) {
            fprintf(ptr_file,
                    FMT_RECORD_WRITE,
                    ptr_table->ptr_records[ind].id,
                    ptr_table->ptr_records[ind].last_name,
                    ptr_table->ptr_records[ind].first_name,
                    ptr_table->ptr_records[ind].grade);
        }
        fclose(ptr_file);
    }

    return result;
}

student_err_t student_table_load(      student_table_t *ptr_table,
                                 const char            *ptr_filename)
{
    student_err_t result   = ST_OK;
    FILE         *ptr_file = fopen(ptr_filename, FILE_MODE_READ);

    if (ptr_file == NULL) {
        result = ST_ERR_FILE_OPEN;
    } else {
        student_table_free(ptr_table);
        result = student_table_init(ptr_table);

        if (!result) {
            student_t tmp = {0};

            while (fscanf(ptr_file,
                          FMT_RECORD_READ,
                          &tmp.id,
                          tmp.last_name,
                          tmp.first_name,
                          &tmp.grade) == FMT_RECORD_FIELDS && !result) {
                result = student_table_add(ptr_table, &tmp);
            }

            /*
             * Проверяем причину остановки цикла.
             * Если ошибок выделения памяти (result) нет, проверяем, дошли ли мы до конца файла (EOF).
             * Если feof() ложен и ferror() ложен, значит fscanf вернул не FMT_RECORD_FIELDS и не EOF.
             */
            if (!result && !feof(ptr_file) && !ferror(ptr_file)) {
                result = ST_ERR_FILE_READ;
            }
        }

        fclose(ptr_file);
    }

    return result;
}

void student_table_print(const student_table_t *ptr_table)
{
    if (ptr_table->count) {
        printf(FMT_TABLE_HEADER,
               FMT_COL_ID,
               FMT_COL_LAST,
               FMT_COL_FIRST,
               FMT_COL_GRADE);
        printf(FMT_TABLE_SEP);

        for (size_t ind = 0U; ind < ptr_table->count; ind++) {
            printf(FMT_TABLE_ROW,
                   ptr_table->ptr_records[ind].id,
                   ptr_table->ptr_records[ind].last_name,
                   ptr_table->ptr_records[ind].first_name,
                   ptr_table->ptr_records[ind].grade);
        }
    }
}
