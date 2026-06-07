#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include "student.h"

#define MSG_INIT_OK      "Таблица успешно инициализирована. Ёмкость: %u\n\n"
#define MSG_INIT_FAIL    "Не удалось инициализировать таблицу: %s\n"
#define MSG_STATE        "Текущее состояние таблицы:\n"
#define MSG_AVG_OK       "Средний балл студентов: %.2f\n\n"
#define MSG_AVG_FAIL     "Ошибка при расчете среднего балла: %s\n\n"
#define MSG_FOUND_ID     "Найден студент с ID %u: %s %s, Оценка: %u\n\n"
#define MSG_NOT_FOUND_ID "Студент с ID %u не найден.\n\n"
#define MSG_FOUND_NAME   "По запросу '%s' найдено %zu совпадений:\n"
#define MSG_FOUND_ENTRY  "  ID: %u, %s %s\n"
#define MSG_FOUND_ERR    "Ошибка поиска по фамилии: %s\n"
#define MSG_SORT_START   "Сортируем...\n"
#define MSG_SAVE_OK      "Таблица успешно сохранена в файл '%s'\n\n"
#define MSG_SAVE_FAIL    "Не удалось сохранить файл: %s\n\n"
#define MSG_DEL_START    "Удаляем студента с ID %u...\n"
#define MSG_DEL_AFTER    "После удаления:\n"
#define MSG_DEL_FAIL     "Ошибка удаления: %s\n"
#define MSG_MEM_FREE     "Память освобождена.\n\n"
#define MSG_LOAD_OK      "Данные успешно восстановлены из файла:\n"
#define MSG_LOAD_FAIL    "Ошибка при загрузке файла: %s\n"
#define MSG_TEST_DONE    "Тестирование успешно завершено\n"

#define HDR_STEP1        "1. Инициализация таблицы\n"
#define HDR_STEP2        "2. Наполнение таблицы данными\n"
#define HDR_STEP3        "3. Расчет средней оценки\n"
#define HDR_STEP4        "4. Поиск студента по ID\n"
#define HDR_STEP5        "5. Поиск студентов по фамилии\n"
#define HDR_STEP6        "6. Сортировка по оценке\n"
#define HDR_STEP7        "7. Сохранение данных в файл\n"
#define HDR_STEP8        "8. Удаление записи из таблицы\n"
#define HDR_STEP9        "9. Освобождение памяти текущей таблицы\n"
#define HDR_STEP10       "10. Загрузка данных из созданного файла в новую таблицу\n"

#define SEARCH_ID        102U
#define DELETE_ID        103U
#define SEARCH_BUF_SIZE  2U
#define STUDENT_ID_1     101U
#define STUDENT_ID_2     102U
#define STUDENT_ID_3     103U
#define STUDENT_ID_4     104U
#define STUDENT_GRADE_1  5U
#define STUDENT_GRADE_2  4U
#define STUDENT_GRADE_3  3U
#define STUDENT_GRADE_4  5U

#define DB_FILENAME      "students_db.txt"
#define SEARCH_LAST_NAME "Иванов"

#define ALL_CORRECT      0
#define ERR_INIT         1

/* Вспомогательная функция: сопоставление кода ошибки со строкой */
const char *get_error_string(student_err_t err) {
    const char *ptr_result = "UNKNOWN ERROR";
    switch (err) {
        case ST_OK:                  ptr_result = "OK";               break;
        case ST_ERR_ALLOC:           ptr_result = "ALLOCATION ERROR"; break;
        case ST_ERR_NOT_FOUND:       ptr_result = "NOT FOUND";        break;
        case ST_ERR_EMPTY:           ptr_result = "TABLE EMPTY";      break;
        case ST_ERR_FILE_OPEN:       ptr_result = "FILE OPEN ERROR";  break;
        case ST_ERR_FILE_READ:       ptr_result = "FILE READ ERROR";  break;
        case ST_ERR_BUFFER_OVERFLOW: ptr_result = "BUFFER OVERFLOW";  break;
        default:                                                      break;
    }
    return ptr_result;
}

int main(void) {
    student_table_t table;
    student_err_t   err       = ST_OK;
    int32_t         exit_code = ALL_CORRECT;

    /* Шаг 1: Инициализация таблицы */
    printf(HDR_STEP1);
    err = student_table_init(&table);
    if (err != ST_OK) {
        fprintf(stderr, MSG_INIT_FAIL, get_error_string(err));
        exit_code = ERR_INIT;
    }

    if (!exit_code) {
        printf(MSG_INIT_OK, STUDENT_TABLE_INIT_CAP);

        /* Шаг 2: Наполнение таблицы */
        printf(HDR_STEP2);
        student_t s1 = {STUDENT_ID_1, "Иванов",  "Иван",   STUDENT_GRADE_1};
        student_t s2 = {STUDENT_ID_2, "Петрова", "Анна",   STUDENT_GRADE_2};
        student_t s3 = {STUDENT_ID_3, "Иванов",  "Сергей", STUDENT_GRADE_3};
        student_t s4 = {STUDENT_ID_4, "Сидоров", "Олег",   STUDENT_GRADE_4};

        student_table_add(&table, &s1);
        student_table_add(&table, &s2);
        student_table_add(&table, &s3);
        student_table_add(&table, &s4);

        printf(MSG_STATE);
        student_table_print(&table);
        printf("\n");

        /* Шаг 3: Средняя оценка */
        printf(HDR_STEP3);
        double avg_grade = 0.0;
        err = student_table_avg_grade(&table, &avg_grade);
        if (err == ST_OK) {
            printf(MSG_AVG_OK, avg_grade);
        } else {
            printf(MSG_AVG_FAIL, get_error_string(err));
        }

        /* Шаг 4: Поиск по ID */
        printf(HDR_STEP4);
        student_t *ptr_found = student_table_find_by_id(&table, SEARCH_ID);
        if (ptr_found != NULL) {
            printf(MSG_FOUND_ID,
                   ptr_found->id,
                   ptr_found->last_name,
                   ptr_found->first_name,
                   ptr_found->grade);
        } else {
            printf(MSG_NOT_FOUND_ID, SEARCH_ID);
        }

        /* Шаг 5: Поиск по фамилии */
        printf(HDR_STEP5);
        student_t search_buffer[SEARCH_BUF_SIZE];
        size_t    found_count = 0U;

        err = student_table_find_by_name(&table, SEARCH_LAST_NAME,
                                         search_buffer, SEARCH_BUF_SIZE,
                                         &found_count);
        if (err == ST_OK) {
            printf(MSG_FOUND_NAME, SEARCH_LAST_NAME, found_count);
            for (size_t ind = 0U; ind < found_count; ind++) {
                printf(MSG_FOUND_ENTRY,
                       search_buffer[ind].id,
                       search_buffer[ind].last_name,
                       search_buffer[ind].first_name);
            }
        } else {
            printf(MSG_FOUND_ERR, get_error_string(err));
        }
        printf("\n");

        /* Шаг 6: Сортировка */
        printf(HDR_STEP6);
        printf(MSG_SORT_START);
        student_table_sort_by_grade(&table);
        student_table_print(&table);
        printf("\n");

        /* Шаг 7: Сохранение в файл */
        printf(HDR_STEP7);
        err = student_table_save(&table, DB_FILENAME);
        if (err == ST_OK) {
            printf(MSG_SAVE_OK, DB_FILENAME);
        } else {
            printf(MSG_SAVE_FAIL, get_error_string(err));
        }

        /* Шаг 8: Удаление записи */
        printf(HDR_STEP8);
        printf(MSG_DEL_START, DELETE_ID);
        err = student_table_remove(&table, DELETE_ID);
        if (err == ST_OK) {
            printf(MSG_DEL_AFTER);
            student_table_print(&table);
        } else {
            printf(MSG_DEL_FAIL, get_error_string(err));
        }
        printf("\n");

        /* Шаг 9: Освобождение памяти */
        printf(HDR_STEP9);
        student_table_free(&table);
        printf(MSG_MEM_FREE);

        /* Шаг 10: Загрузка из файла в новую таблицу */
        printf(HDR_STEP10);
        student_table_t new_table;
        student_table_init(&new_table);

        err = student_table_load(&new_table, DB_FILENAME);
        if (err == ST_OK) {
            printf(MSG_LOAD_OK);
            student_table_print(&new_table);
        } else {
            printf(MSG_LOAD_FAIL, get_error_string(err));
        }
        printf("\n");

        student_table_free(&new_table);
        printf(MSG_TEST_DONE);
    }

    return exit_code;
}
