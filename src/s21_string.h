/*  Частичная реализация функций библиотеки string.h
    И ряда функций из С++ (Part 1. и Part 5.)
    Обращаем ваше внимание, что есть ряд различий между
    функциями библиотеки и описанными ниже.
    Поведение ряда библиотечных функций неопределено при
    значении одного из аргументов NULL.
    В большинстве написанных функций есть проверка аргументов,
    а так же изменена логика ответа.

    Ряд функций все же требует от программиста быть внимательным
    к достаточной длине принимающей строки.

    Функции из Part 5. выделяют область памяти, и передают указатель.
    Программист обязан следить за очисткой памяти сам.
*/

#ifndef S21_STRING_H
#define S21_STRING_H

typedef long unsigned int s21_size_t;
#define s21_NULL ((void *)0)

void *s21_memchr(const void *string, int symbol, s21_size_t n);             // 1
int s21_memcmp(const void *string1, const void *string2, s21_size_t n);     // 2
void *s21_memcpy(void *dest_string, const void *src_string, s21_size_t n);  // 3
void *s21_memset(void *string, int symbol, s21_size_t n);                   // 4
char *s21_strncat(char *dest_string, const char *src_string,
                  s21_size_t n);                                          // 5
char *s21_strchr(const char *string, int symbol);                         // 6
int s21_strncmp(const char *string1, const char *string2, s21_size_t n);  // 7
char *s21_strncpy(char *dest_string, const char *src_string,
                  s21_size_t n);                                   // 8
s21_size_t s21_strcspn(const char *string1, const char *string2);  // 9
char *s21_strerror(int errnum);                                    // 10
s21_size_t s21_strlen(const char *string);                         // 11
char *s21_strpbrk(const char *string1, const char *string2);       // 12
char *s21_strrchr(const char *string, int symbol);                 // 13
char *s21_strstr(const char *string1, const char *string2);        // 14
char *s21_strtok(char *string, const char *delimiter);             // 15

void *s21_to_upper(const char *string);  // 5.1
void *s21_to_lower(const char *string);  // 5.2
void *s21_insert(const char *src_string, const char *string,
                 s21_size_t start_index);                        // 5.3
void *s21_trim(const char *src_string, const char *trim_chars);  // 5.4

int s21_sprintf(char *string, const char *format, ...);

#endif  // S21_STRING_H