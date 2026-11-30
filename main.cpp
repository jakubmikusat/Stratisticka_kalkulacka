
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "data.h"
#include "numeric.h"
#include "text.h"
#include "graphs.h"


int nacti_volbu()
{
    int volba, znak;

    if (scanf("%d", &volba) != 1)
        volba = -1;

    while ((znak = getchar()) != '\n' && znak != EOF);

    if (znak == EOF)
        return 0;

    return volba;
}


int vyber_zdroj()
{
    printf("\n===== ZDROJ DAT =====\n");
    printf("1. Nacist ze souboru\n");
    printf("2. Zadat z konzole\n");
    printf("0. Zpet\n");
    printf("Vyber: ");

    return nacti_volbu();
}


int vyber_soubor(const char *soubory[], int pocet)
{
    printf("\n===== VYBER SOUBORU =====\n");

    for (int i = 0; i < pocet; i++)
        printf("%d. %s\n", i + 1, soubory[i]);

    printf("0. Zpet\n");
    printf("Vyber: ");

    int volba = nacti_volbu();

    if (volba < 1 || volba > pocet)
        return -1;

    return volba - 1;
}


void obnov_vahy(NumericData *data, double vahy[])
{
    for (size_t i = 0; i < data->count; i++)
        vahy[i] = 1;
}


void nastav_vahy(NumericData *data, double vahy[])
{
    double soucet = 0;
    char radek[100];

    for (size_t i = 0; i < data->count; i++)
    {
        double vaha;

        printf("Hodnota %.2f - vaha: ", data->values[i]);

        if (fgets(radek, sizeof(radek), stdin) == NULL)
            break;

        if (sscanf(radek, "%lf", &vaha) == 1 &&
            isfinite(vaha) && vaha >= 0)
            vahy[i] = vaha;
        else
            printf("Neplatna vaha, zustava puvodni.\n");
    }

    for (size_t i = 0; i < data->count; i++)
        soucet += vahy[i];

    if (soucet == 0)
    {
        obnov_vahy(data, vahy);
        printf("Nulovy soucet vah, vahy obnoveny na 1.\n");
    }
}


void vypis_ciselne(FILE *f, NumericData *data, double vahy[])
{
    fprintf(f, "\n===== CISELNE VYSLEDKY =====\n");
    fprintf(f, "Pocet hodnot: %zu\n", data->count);
    fprintf(f, "Prumer: %.2f\n", prumer(data));
    fprintf(f, "Vazeny prumer: %.2f\n", vazeny_prumer(data, vahy));
    fprintf(f, "Modus: %.2f\n", modus(data));
    fprintf(f, "Median: %.2f\n", median(data));
    fprintf(f, "Rozptyl: %.2f\n", rozptyl(data));
    fprintf(f, "Smerodatna odchylka: %.2f\n",
            smerodatna_odchylka(data));
}



void vypis_textove(FILE *f, TextData *data)
{
    fprintf(f, "\n===== TEXTOVE VYSLEDKY =====\n");
    fprintf(f, "Pocet znaku: %zu\n", data->length);
    fprintf(f, "Pocet slov: %zu\n", (size_t)pocet_slov(data));
}


void menu_ciselne()
{
    const char *soubory[] = {
        "data/01_vysky_studentu.txt",
        "data/02_znamky.txt",
        "data/03_casy_behu.txt",
        "data/04_hmotnost_osob.txt",
        "data/05_vysledky_testu.txt"
    };

    const char *nazvy[] = {
        "Vyska studentu", "Znamka", "Cas",
        "Hmotnost", "Vysledky"
    };

    const char *jednotky[] = {
        "cm", "hodnota", "s", "kg", "body"
    };

    while (1)
    {
        int zdroj = vyber_zdroj();

        if (zdroj == 0)
            return;

        NumericData data = {NULL, 0, 0};

        const char *nazev = "Hodnota";
        const char *jednotka = "";

        int nacteno = 0;

        if (zdroj == 1)
        {
            int i = vyber_soubor(soubory, 5);

            if (i == -1)
                continue;

            nacteno = load_numbers(soubory[i], &data);
            nazev = nazvy[i];
            jednotka = jednotky[i];
        }
        else if (zdroj == 2)
            nacteno = input_numbers(&data);
        else
            continue;

        if (!nacteno || data.count == 0)
        {
            printf("Chyba pri nacitani dat.\n");
            free_numeric(&data);
            continue;
        }

        double *vahy = (double *)malloc(data.count * sizeof(double));

        if (vahy == NULL)
        {
            free_numeric(&data);
            printf("Nedostatek pameti.\n");
            continue;
        }

        obnov_vahy(&data, vahy);
        //vypis_ciselne(stdout, &data, vahy);

        while (1)
        {
            printf("\n===== CISELNA DATA =====\n");
            printf("1. Vypsat vysledky\n");
            printf("2. Zobrazit histogram\n");
            printf("3. Ulozit vysledky\n");
            printf("4. Nastavit vlastni vahy\n");
            printf("5. Obnovit vahy\n");
            printf("0. Zpet\n");
            printf("Vyber: ");

            int volba = nacti_volbu();

            if (volba == 0)
                break;

            else if (volba == 1)
                vypis_ciselne(stdout, &data, vahy);

            else if (volba == 2)
                draw_histogram(&data, nazev, jednotka);

            else if (volba == 3)
            {
                FILE *f = fopen("vysledky_ciselne.txt", "w");

                if (f == NULL)
                {
                    printf("Chyba pri otevreni souboru.\n");
                    continue;
                }

                fprintf(f, "Data: %s %s\n", nazev, jednotka);
                vypis_ciselne(f, &data, vahy);

                fprintf(f, "\nHodnoty a vahy:\n");

                for (size_t i = 0; i < data.count; i++)
                    fprintf(f, "%.2f - %.2f\n", data.values[i], vahy[i]);

                if (fclose(f) == 0)
                    printf("Ulozeno do vysledky_ciselne.txt\n");
                else
                    printf("Chyba pri ukladani.\n");
            }

            else if (volba == 4)
            {
                nastav_vahy(&data, vahy);
                printf("Vazeny prumer: %.2f\n",
                       vazeny_prumer(&data, vahy));
            }

            else if (volba == 5)
            {
                obnov_vahy(&data, vahy);
                printf("Vahy byly obnoveny.\n");
            }

            else
                printf("Neplatna volba.\n");
        }

        free(vahy);
        free_numeric(&data);
    }
}


void menu_textove()
{
    const char *soubory[] = {
        "data/07_text_statistika.txt",
        "data/08_text_programovani.txt",
        "data/09_text.txt"
    };

    while (1)
    {
        int zdroj = vyber_zdroj();

        if (zdroj == 0)
            return;

        TextData data = {NULL, 0, 0};
        int nacteno = 0;

        if (zdroj == 1)
        {
            int i = vyber_soubor(soubory, 3);

            if (i == -1)
                continue;

            nacteno = load_text(soubory[i], &data);
        }
        else if (zdroj == 2)
            nacteno = input_text(&data);
        else
            continue;

        if (!nacteno || data.length == 0)
        {
            printf("Chyba pri nacitani textu.\n");
            free_text(&data);
            continue;
        }

        int pismena[26] = {0};
        int delky[15] = {0};

        cetnost_pismen(&data, pismena);
        cetnost_delek_slov(&data, delky, 15);

        //vypis_textove(stdout, &data);

        while (1)
        {
            printf("\n===== TEXTOVA DATA =====\n");
            printf("1. Vypsat vysledky\n");
            printf("2. Histogram pismen\n");
            printf("3. Histogram delek slov\n");
            printf("4. Ulozit vysledky\n");
            printf("0. Zpet\n");
            printf("Vyber: ");

            int volba = nacti_volbu();

            if (volba == 0)
                break;

            else if (volba == 1)
                vypis_textove(stdout, &data);

            else if (volba == 2)
                draw_text_histogram(pismena, 26, 1);

            else if (volba == 3)
                draw_text_histogram(delky, 15, 2);

            else if (volba == 4)
            {
                FILE *f = fopen("vysledky_textove.txt", "w");

                if (f == NULL)
                {
                    printf("Chyba pri otevreni souboru.\n");
                    continue;
                }

                vypis_textove(f, &data);

                fprintf(f, "\nCetnost pismen:\n");

                for (int i = 0; i < 26; i++)
                    fprintf(f, "%c: %d\n", 'A' + i, pismena[i]);

                fprintf(f, "\nDelky slov:\n");

                for (int i = 0; i < 14; i++)
                    fprintf(f, "%d: %d\n", i + 1, delky[i]);

                fprintf(f, "15+: %d\n", delky[14]);

                if (fclose(f) == 0)
                    printf("Ulozeno do vysledky_textove.txt\n");
                else
                    printf("Chyba pri ukladani.\n");
            }

            else
                printf("Neplatna volba.\n");
        }

        free_text(&data);
    }
}


int main()
{
    while (1)
    {
        printf("\n===== STATISTICKA KALKULACKA =====\n");
        printf("1. Ciselna data\n");
        printf("2. Textova data\n");
        printf("0. Ukoncit program\n");
        printf("Vyber: ");

        int volba = nacti_volbu();

        if (volba == 0)
            break;
        else if (volba == 1)
            menu_ciselne();
        else if (volba == 2)
            menu_textove();
        else
            printf("Neplatna volba.\n");
    }

    return 0;
}
