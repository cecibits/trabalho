#ifndef COMPROMISSO_H
#define COMPROMISSO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum {
    AULA,
    EVENTO,
    ORIENTACAO,
    REUNIAO,
    PARTICULAR
} TipoCompromisso;

typedef enum {
    Graduação,
    Especialização,
    Mestrado
} Nivel;

typedef struct compromisso {
    TipoCompromisso tipo;
    int identificador;
    char data[11];
    char hora[6];
    int grau_de_prioridade;
    int identificador_conflito;
} Compromisso;

void Compromisso_getDescricao(Compromisso* c, char* buffer);
int Compromisso_getDuracaoMinutos(Compromisso* c);
bool Compromisso_isAdiavel(Compromisso* c);
int Compromisso_calcularPrioridadeFinal(Compromisso* c);

#endif
