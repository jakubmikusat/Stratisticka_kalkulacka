#include "numeric.h"
#include "data.h"
#include "math.h"
#include "stdio.h"
#include <stdlib.h>


double prumer(NumericData *data)
{

    if (data == NULL || data->count == 0)
    {
        printf("pole je prazdne\n");
        return NAN;
    }

    double sum = 0;

    for(size_t i = 0; i < data->count; i++)
    {
        sum += data->values[i];
    }

    return sum/data->count;
}

//bubble sort
double sort(NumericData *data)
{
    if (data == NULL || data->count == 0)
    {
        printf("pole je prazdne\n");
        return NAN;
    }

    for (size_t i = 0; i < data->count; i++)
    {
        for (size_t j = 0; j + 1 < data->count - i; j++)
        {
            if (data->values[j] > data->values[j + 1])
            {
                double temp = data->values[j];
                data->values[j] = data->values[j + 1];
                data->values[j + 1] = temp;
            }
        }
    }
    return 0;
}

double vazeny_prumer(NumericData *data, double vahy[])
{
    if (data == NULL || data->count == 0 || vahy == NULL)
    {
        return NAN;
    }

    double citatel = 0;
    double suma_vah = 0;

    for (size_t i = 0; i < data->count; i++)
    {
        citatel += data->values[i] * vahy[i];
        suma_vah += vahy[i];
    }

    if (suma_vah == 0)
    {
        return NAN;
    }

    return citatel / suma_vah;
}

double modus(NumericData *data)
{
    if (data == NULL || data->count == 0)
    {
        printf("pole je prazdne\n");
        return NAN;
    }

    double najcastejsie = data->values[0];
    size_t max_pocet = 0;

    for (size_t i = 0; i < data->count; i++)
    {
        size_t pocet = 0;

        for (size_t j = 0; j < data->count; j++)
        {
            if (data->values[j] == data->values[i])
            {
                pocet++;
            }
        }

        if (pocet > max_pocet)
        {
            max_pocet = pocet;
            najcastejsie = data->values[i];
        }
    }

    if (max_pocet <= 1 && data->count > 1)
    {
        return NAN;
    }
    return najcastejsie;
}

double median(NumericData *data)
{
    if (data == NULL || data->count == 0)
    {
        printf("pole je prazdne\n");
        return NAN;
    }

    NumericData kopie;
    kopie.count = data->count;
    kopie.capacity = data->count;
    kopie.values = (double *)malloc(kopie.count * sizeof(double));

    for (size_t i = 0; i < data->count; i++)
    {
        kopie.values[i] = data->values[i];
    }

    sort(&kopie);

    double vysledok;
    size_t stred = kopie.count / 2;

    if (kopie.count % 2 == 1)
    {
        vysledok = kopie.values[stred];
    }
    else
    {
        vysledok = (kopie.values[stred - 1] + kopie.values[stred]) / 2.0;
    }

    free(kopie.values);
    return vysledok;
}

double rozptyl(NumericData *data)
{
    if (data == NULL || data->count == 0)
    {
        printf("pole je prazdne\n");
        return NAN;
    }
    double p = prumer(data);
    double sum = 0.0;

    for (size_t i = 0; i < data->count; i++) {
        double odchylka = data->values[i] - p;
        sum += odchylka * odchylka;
    }
    return sum / data->count;
}

double smerodatna_odchylka(NumericData *data) {
    if ( data->count == 0) {
        return NAN;
    }
    return sqrt(rozptyl(data));
}