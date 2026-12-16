// Лабораторная 5.
// - указатели на функции
// - структуры

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"


double sum(double n1, double n2);
double sub(double n1, double n2);
double mul(double n1, double n2);
double divDouble(double n1, double n2);
int parseOperand(const char * str, double ans, double * value);
void printArrInt(const int arr[], size_t size);
void printArrDouble(const double arr[], size_t size);
void printArrStr(char * arr[], size_t size);
char cmpInt(const void * n1, const void * n2);
char cmpDouble(const void * n1, const void * n2);
char cmpStr(const void * s1, const void * s2);
void exchange(void *i, void *j, size_t size);
void sort(void * arr, size_t count, size_t elemSize, char (* cmp)(const void *, const void *));
int calcAdditiveInverse(int x);
int calcSquare(int x);
int calcDouble(int x);
void printBook(const Book * book);


int main()
{
    // --- Задание 1. Указатель на функцию. "Калькулятор" ---
    // Напишите функции:
    // 1) sum - принимает два значения типа double и возвращает сумму
    // 2) sub - разность
    // 3) mul - произведение
    // 4) div - результат деления
    // 5) возведение в степень - можно воспользоваться pow() из <math.h>

    // Сделайте интерфейс калькулятора.
    // Пока пользователь хочет пользоваться калькулятором (пока не введёт символ 'x'),
    // он может вводить два значения (два числа) и знак операции;
    // результат выводится на экран.
    // Также пользователь может вводить в качестве одного из значений ANS,
    // что соответствует последнему результату вычислений.
    // Если ввод некорректный, нужно сообщить об этом пользователю и продолжить работу

    /* Пример:
        (пользователь) 1 + 4
        (вывод) 5
        (пользователь) 3 * ANS
        (вывод) 15
        (пользователь) 3++
        (вывод) incorrect input, please try again
        (пользователь) x
        (вывод) bye bye
    */

    {
        printf("-1-\n");
        printf("Welcome to the Calculator\n");

        const char * exitMsg = "Enter 'x' to exit\n";
        const char * incInpMsg = "Incorrect input, please try again\n";
        const char * divZeroMsg = "Cannot divide by zero, please try again\n";
        const char * byeMsg = "Bye bye\n";

        printf("%s", exitMsg);

        char line[128];
        char left[32], op[32], right[32], extra[2];
        double ans = 0.0;
        while(1) {
            
            if (fgets(line, sizeof(line), stdin) == NULL) {
                break;
            }
            
            int parts = sscanf(line, "%31s %31s %31s %1s", left, op, right, extra);
            if (parts == EOF) {
                printf("%s", exitMsg);
                continue;
            }
            if ((parts == 1) && (strcmp(left, "x") == 0)) {
                printf("%s", byeMsg);
                break;
            }
            if (parts != 3) {
                printf("%s", incInpMsg);
                continue;
            }
            
            if (op[1] != '\0') {
                printf("%s", incInpMsg);
                continue; 
            }
            double (*operation)(double, double);
            switch (op[0])
            {
                case '+':
                    operation = sum;
                    break;
                case '-':
                    operation = sub;
                    break;
                case '*':
                    operation = mul;
                    break;
                case '/':
                    operation = divDouble;
                    break;
                case '^':
                    operation = pow;
                    break;
                default:
                    operation = NULL;
            }

            if (operation == NULL) {
                printf("%s", incInpMsg);
                continue;
            }

            double x, y;
            if (!parseOperand(left, ans, &x)) {
                printf("%s", incInpMsg);
                continue;
            }
            if (!parseOperand(right, ans, &y)) {
                printf("%s", incInpMsg);
                continue;
            }

            if (op[0] == '/' && y == 0.0) {
                printf("%s", divZeroMsg);
                continue;
            }

            ans = operation(x, y);
            printf("%g\n", ans);
        }
    }


    printf("-2-\n");
    // --- Задание 2. Указатель на функцию в качестве аргумента ---
    // 2а. Реализуйте функцию сортировки любых объектов sort, которая принимает следующие параметры:
    // 1) указатель на первый сортируемый элемент (void*)
    // 2) количество сортируемых элементов
    // 3) размер элемента в байтах
    // 4) указатель на функцию сравнения элементов, которая принимает также два указателя и возвращает char
    //    (отрицательный, 0 или положительный)

    // В качестве примера напишите функцию cmpInt,
    // которая принимает два void указателя и
    // возвращает тип char - результат сравнения:
    // <0 - первый элемент меньше, чем второй
    // =0 - равны
    // >0 - первый элемент больше, чем второй

    // Пример использования:

    {
        int a[] = {5, 7, 3, -1, 2, 3};
        size_t aLen = sizeof(a) / sizeof(*a);
        printArrInt(a, aLen);
        sort((void*)a, aLen, sizeof(int), cmpInt);
        printArrInt(a, aLen);
    }


    // Задание 2б. По аналогии с 8а создайте вспомогательную
    // функцию cmpDouble. Примените функцию сортировки к массиву дробных чисел
    {
        double arD[] = {5.641, 7.32, 7.319, 3, -1.6, 2.2, 3.7};
        size_t arDLen = sizeof(arD) / sizeof(*arD);
        printArrDouble(arD, arDLen);
        sort((void*)arD, arDLen, sizeof(double), cmpDouble);
        printArrDouble(arD, arDLen);
    }

    // Задание 2в. По аналогии с 8а создайте вспомогательные
    // функцию cmpStr; вызовите написанную ранее функцию
    // для сортировки массива указателей на строки.
    {
        char* arStr[] = {"QQQ", "SDF", "qqq", "ABCD", "ABC"};
        size_t arStrLen = sizeof(arStr) / sizeof(*arStr);
        printArrStr(arStr, arStrLen);
        sort((void*)arStr, arStrLen, sizeof(char *), cmpStr);
        printArrStr(arStr, arStrLen);
    }


    // --- Задание 3. Массивы указателей на функцию ---
    // Напишите несколько функций вида
    // int calcNumber(int);
    // int calcAnotherNumber(int);
    // и так далее

    // Объявите и проинициализируйте массив указателей на функции.
    // Вызовите различные функции из массива

    {
        printf("-3-\n");

        int num;
        scanf("%d", &num);

        int (*functionsArray[])(int) = {calcAdditiveInverse, calcSquare, calcDouble};
        size_t count = sizeof(functionsArray) / sizeof(*functionsArray);

        for (size_t i = 0; i < count; i++) {
            printf("%d\n", functionsArray[i](num));
        }
    }


    {
        // --- Задание 4. Структуры ---
        printf("-4-\n");
        // Задание 4a. Объявите структуру Book, описывающую книгу
        // (автор, заглавие, год издания, цена, категория…).
        // Подумайте, какого типа могут быть поля структуры.
        // Объявление структуры рекомендуется выносить в заголовочный файл.

        // book.h
        
        // Задание 4б. Создайте разными способами (статический, динамический)
        // экземпляры (объекты) типа Book
        struct Book book1;
        Book *book2 = (Book *)malloc(sizeof(Book));

        // Задание 4в. Заполните поля созданных объектов.
        // Напоминание: в строках нужна "защита" от выхода за границы массива.

        snprintf(book1.author, sizeof(book1.author), "%s", "Aditya Y. Bhargava");
        snprintf(book1.title, sizeof(book1.title), "%s", "Grokking Algorithms");
        book1.year = 2016;
        book1.price = 42.5;
        book1.category = PROGRAMMING;

        snprintf(book2->author, sizeof(book2->author), "%s", "Michio Kaku");
        snprintf(book2->title, sizeof(book2->title), "%s", "Physics of the Impossible");
        book2->year = 2008;
        book2->price = 17.50;
        book2->category = SCIENCE;        

        // Задание 4г. Напишите функцию, выводящую на экран реквизиты книги.
        // Подумайте, как эффективнее передавать экземпляр Book в функцию.

        printBook(&book1);
        printBook(book2);

        free(book2);
        book2 = NULL;
    }

    return 0;
}


// 1
double sum(double n1, double n2)
{
    return n1 + n2;
}


double sub(double n1, double n2)
{
    return n1 - n2;
}


double mul(double n1, double n2)
{
    return n1 * n2;
}


double divDouble(double n1, double n2)
{
    return n1 / n2;
}


int parseOperand(const char * str, double ans, double * value)
{
    if (strcmp(str, "ANS") == 0) {
        *value = ans;
        return 1;
    }

    char * endptr = NULL;
    *value = strtod(str, &endptr);

    if (endptr == str || *endptr != '\0') return 0;
    return 1;
}


// 2
void printArrInt(const int arr[], size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}


void printArrDouble(const double arr[], size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf("%g ", arr[i]);
    }
    printf("\n");
}


void printArrStr(char * arr[], size_t size)
{
    for (size_t i = 0; i < size; i++) {
        printf("%s ", arr[i]);
    }
    printf("\n");
}


char cmpInt(const void * n1, const void * n2)
{
    int x = *(const int *)n1;
    int y = *(const int *)n2;
    if (x < y) return -1;
    if (x == y) return 0;
    return 1;
}


char cmpDouble(const void * n1, const void * n2)
{
    double x = *(const double *)n1;
    double y = *(const double *)n2;
    if (x < y) return -1;
    if (x == y) return 0;
    return 1;
}


char cmpStr(const void * s1, const void * s2)
{
    const char * str1 = *(const char * const *)s1;
    const char * str2 = *(const char * const *)s2;
    int res = strcmp(str1, str2);
    if (res < 0) return -1;
    if (res == 0) return 0;
    return 1;
}


void exchange(void *i, void *j, size_t size) 
{
    unsigned char * ptr1 = i, * ptr2 = j;

    for (size_t k = 0; k < size; k++) {
        unsigned char tmp = *ptr1;
        *ptr1 = *ptr2;
        *ptr2 = tmp;

        ptr1++;
        ptr2++;
    }
}


void sort(void * arr, size_t count, size_t elemSize, char (* cmp)(const void *, const void *))
{   
    if (arr == NULL || cmp == NULL || count < 2) return;
    unsigned char * base = (unsigned char *)arr;
    for (size_t i = 0; i < count - 1; i++) {
        size_t min_idx = i;

        for (size_t j = i + 1; j < count; j++) {
            if (cmp(base + j * elemSize, base + min_idx * elemSize) < 0) {
                min_idx = j;
            }
        }
        
        if (min_idx != i) {
            exchange(base + i * elemSize, base + min_idx * elemSize, elemSize);
        }
    }
}

// 3
int calcAdditiveInverse(int x)
{
    return -x;
}


int calcSquare(int x)
{
    return x * x;
}


int calcDouble(int x)
{
    return x * 2;
}


// 4
void printBook(const Book * book)
{
    if (book == NULL) return;
    static const char *categoryNames[] = {"Science", "Biography", "History", "Programming"};
    const char * category = categoryNames[book->category];
    printf("%s, %s, %d, %.2f$, %s\n", book->author, book->title, book->year, book->price, category);
}
