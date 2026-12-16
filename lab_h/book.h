#pragma once

enum Category
{
    SCIENCE,
    BIOGRAPHY,
    HISTORY,
    PROGRAMMING
};

struct Book
{
    char author[100];
    char title[100];
    int year;
    float price;
    enum Category category; 
};

typedef struct Book Book;