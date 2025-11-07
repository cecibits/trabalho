#ifndef REUNIAO_H
#define REUNIAO_H

#include "compromisso.h"

typedef struct reuniao_de_departamento {
    Compromisso base;
    int duracao_min;
    bool adiavel;
} Reuniao;

Compromisso* criar_reuniao(int id, char* data, char* hora, int grau_p, int duracao, bool adiavel);

#endif
