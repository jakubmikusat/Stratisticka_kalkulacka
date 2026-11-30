#pragma once
#include <stddef.h>


typedef struct {
    double *values;
    size_t count;
    size_t capacity;
} NumericData;


int load_numbers(const char *filename, NumericData *data);
void free_numeric(NumericData *data);

int input_numbers(NumericData *data);

typedef struct {
    char *text;
    size_t length;
    size_t capacity;
} TextData;

int load_text(const char *filename, TextData *data);
void free_text(TextData *data);

int input_text(TextData *data);