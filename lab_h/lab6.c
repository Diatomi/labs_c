/*
    ╔═══════════════════════════════╗
    ║          THE BOSS LAB         ║
    ╚═══════════════════════════════╝
         .-=========-.
         ( o )   ( o )
          |/ \___/ \|
           \  | |  /
            \_____/
             |   |
        /----|   |----\
       /     |   |     \.          /|
      /      |___|      \.        / |
     /      /=====\      \.      /  |
    /      |#######|      \.    /___/
   /       |#######|       \.    ||
  /        |#######|        \.   ||
 /         |#######|         \   ||
/          |#######|          \  ||
*/


#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "library.h"


void printBook(const Book * book);
void printLibrary(const Library * lib);
void clearInputBuffer(void);
int readString(char * buf, size_t size);
int inputBook(Book * book);
int addBook(Library * lib, const Book * book);
int removeBook(Library * lib, size_t cardNum);
int editBook(Library * lib, size_t cardNum);
int saveLibrary(const Library * lib, const char * filename);
int loadLibrary(Library * lib, const char * filename);


int main()
{
    // Задание 6.1. Создаем «картотеку» книг (структура Book из ЛР5).
    // «Картотека» - это массив структур => нужно такой массив создать.
    // Замечание: размер массива придется увеличивать по мере добавления книг

    // Пользователь должен иметь возможность выполнять
    // разные действия с картотекой => нужно такую возможность ему
    // предоставить: это может выглядеть как вывод "меню" (перечень
    // возможных действий и соответствующих реакций пользователя), например:
    // Распечатать содержимое картотеки: карточки книг и номера карточек (1)
    // Ввести новую книгу с клавиатуры (2)
    // Удалить существующую(ие) (3)
    // Редактировать поля "цена" или "категория" (4)
    // Записать текущее содержимое картотеки в файл (5)
    // Считать из файла содержимое в картотеку (6)
    // ... // по желанию можно добавить другие опции
    // Выход из программы

    // для файлового ввода/вывода используйте функции fprintf и fscanf
    
    
    Library lib = {NULL, 0, 0};

    printf("Welcome to the Library\n");

    while (1) {
        printf("\nLIBRARY MENU\n1. Show Books\n2. Add Book\n3. Remove Book\n4. Edit Book\n5. Save Library to File\n6. Load Library from File\n0. Exit\n");
        printf("Select option (0-6): ");

        int opt;
        int ok1 = scanf("%d", &opt);
        clearInputBuffer();
        if (ok1 == EOF) break;
        if (ok1 != 1) continue;
        
        printf("\n");

        switch (opt)
        {
            case 0:
                printf("Bye\n");
                free(lib.books);
                return 0;
            case 1:
                printf("List of books:\n");
                printLibrary(&lib);
                break;
            case 2: {
                Book temp;
                if (!inputBook(&temp)) {
                    printf("Error: failed to input book\n");
                } else {
                    if (!addBook(&lib, &temp)) {
                        printf("Error: failed to add book\n");
                    } else {
                        printf("Book added successfully\n");
                    }
                }
                break;
            }
            case 3: {
                printf("Choose book to remove:\n");
                printLibrary(&lib);
                if (lib.count == 0) break;

                printf("Number: ");
                size_t cardNum;
                int ok2 = scanf("%zu", &cardNum);
                clearInputBuffer();
                if (ok2 != 1) {
                    printf("Invalid number\n");
                    break;
                }

                if (removeBook(&lib, cardNum)) {
                    printf("Book removed successfully\n");
                } else {
                    printf("Error: failed to remove book\n");
                }
                break;
            }
            case 4: {
                printf("Choose book to edit:\n");
                printLibrary(&lib);
                if (lib.count == 0) break;
                
                printf("Number: ");
                size_t cardNum;
                int ok3 = scanf("%zu", &cardNum);
                clearInputBuffer();
                if (ok3 != 1) {
                    printf("Invalid number\n");
                    break;
                }

                int rc = editBook(&lib, cardNum);
                if (rc == 1) {
                    printf("Book edited successfully\n");
                } else if (rc == 0) {
                    printf("Error: failed to edit book\n");
                }
                break;
            }
            case 5: {
                char filename[100];
                printf("Filename: ");
                if (!readString(filename, sizeof(filename))) {
                    printf("Error: failed to read filename\n");
                } else if (saveLibrary(&lib, filename)) {
                    printf("Library saved to %s successfully\n", filename);
                } else {
                    printf("Error: failed to save library to %s\n", filename);
                }
                break;
            }
            case 6: {
                char filename[100];
                printf("Filename: ");
                if (!readString(filename, sizeof(filename))) {
                    printf("Error: failed to read filename\n");
                } else if (loadLibrary(&lib, filename)) {
                    printf("Library loaded from %s successfully\n", filename);
                } else {
                    printf("Error: failed to load library from %s\n", filename);
                }
                break;
            }
            default:
                printf("Invalid option\n");
        }
        printf("\nPress Enter to continue...");
        clearInputBuffer();
    }

    // Задание 2. Предоставьте пользователю возможность выводить перечень книг
    // в определенном порядке - напишите функцию (функции) сортировки массива
    // по любому из полей структуры.
    // Замечание: признак "по какому полю сортируем" можно ввести с помощью перечисления (enum)

    free(lib.books);
    return 0;
}


void printBook(const Book * book)
{
    if (book == NULL) return;
    printf("%s, %s, %d, $%.2f, %s\n", book->author, book->title, book->year, book->price, book->category);
}


void printLibrary(const Library * lib)
{
    if (lib == NULL) return;
    if (lib->count == 0) {
        printf("Library is empty\n");
        return;
    }

    for (size_t i = 0; i < lib->count; i++) {
        printf("#%zu: ", i + 1);
        printBook(&(lib->books[i]));
    }
}


void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}


int readString(char * buf, size_t size)
{
    if (buf == NULL || size == 0) return 0;
    if (fgets(buf, size, stdin) == NULL) return 0;

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
        return 1;
    }

    clearInputBuffer();
    return 1;
}


int inputBook(Book * book)
{
    if (book == NULL) return 0;

    printf("Author: ");
    if (!readString(book->author, sizeof(book->author))) return 0;

    printf("Title: ");
    if (!readString(book->title, sizeof(book->title))) return 0;
    
    printf("Year: ");
    int ok1 = scanf("%d", &book->year);
    clearInputBuffer();
    if (ok1 != 1) return 0;

    printf("Price ($): ");
    int ok2 = scanf("%f", &book->price);
    clearInputBuffer();
    if (ok2 != 1 || book->price < 0) return 0;

    printf("Category: ");
    if (!readString(book->category, sizeof(book->category))) return 0;

    return 1;
}


int addBook(Library * lib, const Book * book)
{
    if (lib == NULL || book == NULL) return 0;
    if (lib->count == lib->capacity) {
        size_t newCap = (lib->capacity == 0) ? 4 : lib->capacity * 2;
        Book * temp = realloc(lib->books, newCap * sizeof(Book));
        if (temp == NULL) return 0;
        lib->capacity = newCap;
        lib->books = temp;
    }

    lib->books[lib->count] = *book;
    lib->count++;
    return 1;
}


int removeBook(Library * lib, size_t cardNum)
{
    if (lib == NULL || lib->books == NULL || cardNum == 0 || cardNum > lib->count) return 0;

    for (size_t i = cardNum - 1; i < lib->count - 1; i++) {
        lib->books[i] = lib->books[i + 1];
    }
    lib->count--;

    return 1;
}


int editBook(Library * lib, size_t cardNum)
{
    if (lib == NULL || lib->books == NULL || cardNum == 0 || cardNum > lib->count) return 0;

    Book * book = &lib->books[cardNum - 1];

    printf("Pick one of the options:\n1. Edit Price\n2. Edit Category\n0. Back\n");
    printf("Input option: ");
    int opt;
    int ok1 = scanf("%d", &opt);
    clearInputBuffer();
    if (ok1 != 1) return 0;
    if (opt == 0) return -1;

    if (opt == 1) {
        float newPrice;
        while(1) {
            printf("New Price ($): ");
            int ok2 = scanf("%f", &newPrice);
            clearInputBuffer();
            if (ok2 == EOF) return 0;
            if (ok2 == 1 && newPrice >= 0) break;
            printf("Incorrect input, please try again\n");
        }
        book->price = newPrice;
        return 1;
    }

    if (opt == 2) {
        char newCategory[sizeof(book->category)];
        while (1) {
            printf("New Category: ");
            if (!readString(newCategory, sizeof(book->category))) return 0;
            if (newCategory[0] != '\0') break;
            printf("Category cannot be empty, please try again\n");
        }
        strcpy(book->category, newCategory);
        return 1;
    }

    return 0;
}


int saveLibrary(const Library * lib, const char * filename)
{
    if (lib == NULL || filename == NULL) return 0;

    FILE * file = fopen(filename, "w");
    if (file == NULL) return 0;

    for (size_t i = 0; i < lib->count; i++) {
        const Book * book = &lib->books[i];
        fprintf(file, "%s\n%s\n%d\n%f\n%s\n", book->author, book->title, book->year, book->price, book->category);
    }

    fclose(file);

    return 1;
}


int loadLibrary(Library * lib, const char * filename)
{
    if (lib == NULL || filename == NULL) return 0;

    FILE * file = fopen(filename, "r");
    if (file == NULL) return 0;

    Book temp;
    while (1) {
        int rc = fscanf(file, " %99[^\r\n] %99[^\r\n]%d%f %99[^\r\n]", temp.author, temp.title, &temp.year, &temp.price, temp.category);
        if (rc == EOF) break;
        if (rc != 5) {
            fclose(file);
            return 0;
        }

        if (!addBook(lib, &temp)) {
            fclose(file);
            return 0;
        }
    }

    fclose(file);

    return 1;
}