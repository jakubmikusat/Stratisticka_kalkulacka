#pragma once
#include "data.h"

size_t pocet_znaku(TextData *data);

size_t pocet_slov(TextData *data);

void cetnost_pismen(TextData *data, int pismena[26]);

void cetnost_delek_slov(TextData *data, int delky[], int velikost);