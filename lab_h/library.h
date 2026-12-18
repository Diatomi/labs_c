#pragma once
#include <stddef.h>

typedef struct {
    char author[100];
    char title[100];
    int year;
    float price;
    char category[100]; 
} Book;

typedef struct {
    Book * books;
    size_t count;
    size_t capacity;
} Library;