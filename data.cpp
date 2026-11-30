#include "data.h"
#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include <cstdint>
#include <string.h>

int load_numbers(const char *filename, NumericData *data)
{

    FILE *f = fopen(filename, "r");

    if(f == NULL)
    {
        printf("soubor se nepodarilo otevrit\n");
        return -1;
    }


    NumericData temp = {NULL, 0, 0};
    double number;
    int result;

     while((result = fscanf(f, "%lf", &number)) == 1) 
     {
        if (temp.count == temp.capacity) {

            size_t new_capacity = temp.capacity == 0 ? 128 : temp.capacity * 2;

            if (new_capacity < temp.capacity || new_capacity > SIZE_MAX / sizeof(double)) 
            {
                free(temp.values);
                fclose(f);
                return 0;
            }

            double *new_values = (double *) realloc(temp.values, new_capacity * sizeof(double));

            if (new_values == NULL) {
                free(temp.values);
                fclose(f);
                return 0;
            }

            temp.values = new_values;
            temp.capacity = new_capacity;
        }

        temp.values[temp.count] = number;
        temp.count++;
    }

    if (result != EOF || ferror(f) || temp.count == 0) {
        free(temp.values);
        fclose(f);
        return 0;
    }

    fclose(f);

    free(data->values);
    *data = temp;




    return 1;
}


void free_numeric(NumericData *data)
{
    free(data->values);

    data->values = NULL;
    data->count = 0;
    data->capacity = 0;
}




int input_numbers(NumericData *data)
{
    char radek[100];
    double cislo;

    printf("Zadej cisla (prazdny radek = konec):\n");

    while (fgets(radek, sizeof(radek), stdin) != NULL)
    {
        if (radek[0] == '\n')
            break;

        char navic;

        if (sscanf(radek, " %lf %c", &cislo, &navic) != 1)
        {
            printf("Neplatne cislo, zkus to znovu.\n");
            continue;
        }

        if (!isfinite(cislo))
        {
            printf("Neplatne cislo, zkus to znovu.\n");
            continue;
        }

        if (data->count == data->capacity)
        {
            size_t nova_kapacita = data->capacity + 10;

            double *pomocne = (double *)realloc(
                data->values,
                nova_kapacita * sizeof(double)
            );

            if (pomocne == NULL)
            {
                printf("Nedostatek pameti.\n");
                return 0;
            }

            data->values = pomocne;
            data->capacity = nova_kapacita;
        }

        data->values[data->count] = cislo;
        data->count++;
    }

    return data->count > 0;
}






int load_text(const char *filename, TextData *data)
{
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        printf("Soubor se nepodarilo otevrit.\n");
        return 0;
    }

    TextData temp = {NULL, 0, 0};
    int c;

    while ((c = fgetc(f)) != EOF) {

        if (temp.length + 1 >= temp.capacity) {

            size_t new_capacity =
                temp.capacity == 0 ? 128 : temp.capacity * 2;

            if (new_capacity <= temp.capacity) {
                free(temp.text);
                fclose(f);
                return 0;
            }

            char *new_text = (char *)realloc(
                temp.text,
                new_capacity * sizeof(char)
            );

            if (new_text == NULL) {
                free(temp.text);
                fclose(f);
                return 0;
            }

            temp.text = new_text;
            temp.capacity = new_capacity;
        }

        temp.text[temp.length] = (char)c;
        temp.length++;
    }

    if (ferror(f)) {
        free(temp.text);
        fclose(f);
        return 0;
    }

    fclose(f);

    if (temp.length == 0) {
        free(temp.text);
        return 0;
    }

    temp.text[temp.length] = '\0';

    free(data->text);
    *data = temp;

    return 1;
}



int input_text(TextData *data)
{
    char radek[500];

    printf("Zadej text (prazdny radek = konec):\n");

    while (fgets(radek, sizeof(radek), stdin) != NULL)
    {
        if (radek[0] == '\n')
            break;

        size_t delka = strlen(radek);

        // Zvetseni pameti podle potreby
        if (data->length + delka + 1 > data->capacity)
        {
            size_t nova_kapacita = data->length + delka + 100;

            char *pomocne = (char *)realloc(
                data->text,
                nova_kapacita
            );

            if (pomocne == NULL)
            {
                printf("Nedostatek pameti.\n");
                return 0;
            }

            data->text = pomocne;
            data->capacity = nova_kapacita;
        }

        // Pripojeni noveho radku
        strcpy(data->text + data->length, radek);

        data->length += delka;
    }

    return data->length > 0;
}


void free_text(TextData *data)
{
    free(data->text);

    data->text = NULL;
    data->length = 0;
    data->capacity = 0;
}
