
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "graphs.h"
#include "numeric.h"

#define SIRKA 1400
#define VYSKA 900
#define SLOUPCE 15


double gauss(double x, double p, double s)
{
    double z = (x - p) / s;
    return exp(-z * z / 2) / (s * sqrt(2 * 3.14159265));
}


void vykresli_text(SDL_Renderer *r, float x, float y, const char *text)
{
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_SetRenderScale(r, 2, 2);
    SDL_RenderDebugText(r, x / 2, y / 2, text);
    SDL_SetRenderScale(r, 1, 1);
}

void vykresli_graf(NumericData *data, int cetnost[], int n, double min, double max, int typ, const char *nadpis, const char *popisek)
{
    int levy = 120, horni = 120;
    int sirka = 1200, vyska = 630;
    int spodni = horni + vyska;

    float sirka_sloupce = (float)sirka / n;
    double interval = (max - min) / n;
    double max_y = 0, p = 0, s = 0;

    if (data != NULL && data->count > 0)
    {
        p = prumer(data);
        s = smerodatna_odchylka(data);
    }

    for (int i = 0; i < n; i++)
        if (cetnost[i] > max_y)
            max_y = cetnost[i];

    if (s > 0)
    {
        double vrchol = gauss(p, p, s) * data->count * interval;

        if (vrchol > max_y)
            max_y = vrchol;
    }

    max_y = (floor(max_y / 5) + 1) * 5;

    SDL_Window *okno;
    SDL_Renderer *r;

    if (!SDL_Init(SDL_INIT_VIDEO))
        return;

    if (!SDL_CreateWindowAndRenderer("Statisticka kalkulacka",
                                     SIRKA, VYSKA, 0, &okno, &r))
    {
        SDL_Quit();
        return;
    }

    int bezi = 1;
    char text[100];

    while (bezi)
    {
        SDL_Event e;

        while (SDL_PollEvent(&e))
            if (e.type == SDL_EVENT_QUIT)
                bezi = 0;

        SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        SDL_RenderClear(r);

        // mrizka a osa y
        for (int i = 0; i <= 5; i++)
        {
            float y = spodni - i * vyska / 5.0;

            SDL_SetRenderDrawColor(r, 220, 220, 220, 255);
            SDL_RenderLine(r, levy, y, levy + sirka, y);

            sprintf(text, "%.0f", max_y * i / 5);
            vykresli_text(r, 25, y - 8, text);
        }

        // vykresleni sloupcu histogramu
        SDL_SetRenderDrawColor(r, 55, 125, 220, 255);

        for (int i = 0; i < n; i++)
        {
            float h = cetnost[i] / max_y * vyska;

            SDL_FRect obdelnik = {
                levy + i * sirka_sloupce + 1,
                spodni - h,
                sirka_sloupce - 2,
                h
            };

            SDL_RenderFillRect(r, &obdelnik);
        }

        // gaussova krivka
        if (s > 0)
        {
            SDL_SetRenderDrawColor(r, 220, 0, 0, 255);

            for (int i = 0; i < sirka; i++)
            {
                double x1 = min + (max - min) * i / sirka;
                double x2 = min + (max - min) * (i + 1) / sirka;

                double y1 = gauss(x1, p, s) * data->count * interval;
                double y2 = gauss(x2, p, s) * data->count * interval;

                SDL_RenderLine(r, levy + i, spodni - y1 / max_y * vyska,
                               levy + i + 1, spodni - y2 / max_y * vyska);
            }
        }


        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);                        //
        SDL_RenderLine(r, levy, horni, levy, spodni);                   //         osy x a y
        SDL_RenderLine(r, levy, spodni, levy + sirka, spodni);          //

        // popisky osy x
        int pocet = n;

        if (typ == 0)
            pocet = 6;

        for (int i = 0; i < pocet; i++)
        {
            float x = levy + (i + 0.5) * sirka_sloupce;

            if (typ == 0)
            {
                x = levy + i * sirka / 5.0;
                sprintf(text, "%.1f", min + (max - min) * i / 5);
            }
            else if (typ == 1)
                sprintf(text, "%c", 'A' + i);
            else if (i == n - 1)
                sprintf(text, "%d+", i + 1);
            else
                sprintf(text, "%d", i + 1);

            vykresli_text(r, x - strlen(text) * 8, spodni + 20, text);
        }

        vykresli_text(r, SIRKA / 2 - strlen(nadpis) * 8, 40, nadpis);
        vykresli_text(r, 20, 80, "Cetnost");
        vykresli_text(r, SIRKA / 2 - strlen(popisek) * 8, 830, popisek);

        SDL_RenderPresent(r);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(okno);
    SDL_Quit();
}

void draw_histogram(NumericData *data, const char *nazev,
                    const char *jednotka)
{
    if (data == NULL || data->count == 0)
        return;

    double min = data->values[0];
    double max = data->values[0];

    for (size_t i = 0; i < data->count; i++)
    {
        if (data->values[i] < min)
            min = data->values[i];

        if (data->values[i] > max)
            max = data->values[i];
    }

    if (min == max)
    {
        min--;
        max++;
    }

    int cetnost[SLOUPCE] = {0};
    double interval = (max - min) / SLOUPCE;

    for (size_t i = 0; i < data->count; i++)
    {
        int index = (data->values[i] - min) / interval;

        if (index >= SLOUPCE)
            index = SLOUPCE - 1;

        cetnost[index]++;
    }

    char popisek[100];

    if (strlen(jednotka) > 0)
        snprintf(popisek, sizeof(popisek), "%s (%s)", nazev, jednotka);
    else
        snprintf(popisek, sizeof(popisek), "%s", nazev);

    vykresli_graf(data, cetnost, SLOUPCE, min, max, 0,
                  "Histogram a Gaussova krivka", popisek);
}

void draw_text_histogram(int cetnost[], int n, int typ)
{
    if (cetnost == NULL || n <= 0)
        return;

    if (typ == 1)
    {
        vykresli_graf(NULL, cetnost, n, 0, n, 1,
                      "Histogram cetnosti pismen", "Pismeno");
    }
    else if (typ == 2)
    {
        NumericData data = {NULL, 0, 0};

        for (int i = 0; i < n; i++)
            data.count += cetnost[i];

        if (data.count == 0)
            return;

        data.values = (double *)malloc(data.count * sizeof(double));

        if (data.values == NULL)
            return;

        data.capacity = data.count;

        size_t index = 0;

        for (int i = 0; i < n; i++)
            for (int j = 0; j < cetnost[i]; j++)
                data.values[index++] = i + 1;

        vykresli_graf(&data, cetnost, n, 0.5, n + 0.5, 2,
                      "Histogram delek slov a Gaussova krivka",
                      "Delka slova (znaky)");

        free_numeric(&data);
    }
}
