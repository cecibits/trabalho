#ifndef PARTICULAR_H
#define PARTICULAR_H

#include "compromisso.h"

typedef struct particular {
    Compromisso base;
    int duracao_min;
    char motivo[51];
    bool adiavel;
} Particular;

Compromisso* criar_particular(int id, char* data, char* hora, int grau_p, int duracao, char* motivo, bool adiavell);
#endif