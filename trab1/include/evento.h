#ifndef EVENTO_H
#define EVENTO_H

#include "compromisso.h"

typedef struct evento {
    Compromisso base;
    int duracao_dias;
    char nome_do_evento[51];
    char local[51];
} Evento;

Compromisso* criar_evento(int id, char* data, char* hora, int grau_p, int duracao, char* nome_do_evento, char* local);

#endif