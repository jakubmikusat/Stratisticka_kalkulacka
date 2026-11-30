#include "text.h"
#include "data.h"
#include <ctype.h>
#include <stdio.h>

// Pocet znakov (vratane medzier a novych riadkov)
size_t pocet_znaku(TextData *data)
{
    if (data == NULL || data->text == NULL || data->length == 0)
    {
        return 0;
    }

    return data->length;
}

// Pocet slov (oddelenych bielymi znakmi)
size_t pocet_slov(TextData *data)
{
    if (data == NULL || data->text == NULL || data->length == 0)
    {
        return 0;
    }

    size_t pocet = 0;
    int uvnitr_slova = 0;

    for (size_t i = 0; i < data->length; i++)
    {
        unsigned char znak = (unsigned char)data->text[i];

        if (isspace(znak))
        {
            uvnitr_slova = 0;
        }
        else if (uvnitr_slova == 0)
        {
            uvnitr_slova = 1;
            pocet++;
        }
    }

    return pocet;
}

void cetnost_pismen(TextData *data, int pismena[26])
{
    // Vynulovanie pola pre istotu
    for (int i = 0; i < 26; i++)
    {
        pismena[i] = 0;
    }

    if (data == NULL || data->text == NULL || data->length == 0)
    {
        return;
    }

    for (size_t i = 0; i < data->length; i++)
    {
        unsigned char znak = (unsigned char)data->text[i];

        if (isalpha(znak))
        {
            char velke = (char)toupper(znak);
            int index = velke - 'A';

            if (index >= 0 && index < 26)
            {
                pismena[index]++;
            }
        }
    }
}

void cetnost_delek_slov(TextData *data, int delky[], int velikost)
{
    if (delky == NULL || velikost <= 0)
    {
        return;
    }

    for (int i = 0; i < velikost; i++)
    {
        delky[i] = 0;
    }

    if (data == NULL || data->text == NULL || data->length == 0)
    {
        return;
    }

    int aktualna_dlzka = 0;

    for (size_t i = 0; i < data->length; i++)
    {
        unsigned char znak = (unsigned char)data->text[i];

        if (!isspace(znak))
        {
            aktualna_dlzka++;
        }
        else if (aktualna_dlzka > 0)
        {
            int index = aktualna_dlzka - 1;
            if (index >= velikost)
            {
                index = velikost - 1;
            }
            delky[index]++;
            aktualna_dlzka = 0;
        }
    }

    // Ak text nekonci medzerou tak zapocitame aj posledne slovo
    if (aktualna_dlzka > 0)
    {
        int index = aktualna_dlzka - 1;
        if (index >= velikost)
        {
            index = velikost - 1;
        }
        delky[index]++;
    }
}