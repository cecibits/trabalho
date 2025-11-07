#ifndef AULA_H
#define AULA_H

#include "compromisso.h"

typedef struct aula {
    Compromisso base;
    int duracao_min;
    char nome_da_disciplina[51];
    Nivel nivel;
} Aula;

Compromisso* criar_aula(int id, char* data, char* hora, int grau_p, int duracao, char* disciplina, Nivel nivel);

#endif
