/* include/lista.h */
/* Contém apenas as DECLARAÇÕES (protótipos) e Structs. */

#ifndef LISTA_H
#define LISTA_H

#include <stdio.h>
#include <stdlib.h>

// --- DEFINIÇÕES DAS STRUCTS ---
typedef struct Node{
    void* item;
    struct Node* next;
} No;

typedef struct ListaEncadeada{
    No* head;
    int size;
} lista;


// --- PROTÓTIPOS DAS FUNÇÕES ---
// (Note que só temos a assinatura terminando em ';')

lista* lista_criar(void);
void lista_inserir(lista* lista, void* item);
void lista_destruir(lista* lista);
void lista_destruir_superficial(lista* lista);
void* lista_get_item(lista* lista, int index);
void ordena_lista(lista* lista, int (*comparar)(void* a, void* b));

#endif