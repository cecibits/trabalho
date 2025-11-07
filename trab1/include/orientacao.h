#ifndef ORIENTACAO_H
#define ORIENTACAO_H

#include "compromisso.h"

typedef struct orientacao {
    Compromisso base;
    int duracao_min;
    char nome_do_orientado[51];
    Nivel nivel;
    bool adiavel;
} Orientacao;

Compromisso* criar_orientacao(int id, char* data, char* hora, int grau_p, int duracao, char* nome_do_orientado, Nivel nivel, bool adiavel);

#endif
