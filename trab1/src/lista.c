/* src/lista.c */
/* Contém a IMPLEMENTAÇÃO das funções da lista. */

#include "../include/lista.h" // Inclui o próprio header

lista* lista_criar(void) {
    lista* nova_lista = (lista*)malloc(sizeof(lista));
    nova_lista->head = NULL;
    nova_lista->size = 0;
    return nova_lista;
}

void lista_inserir(lista* lista, void* item) {
    No* novo_no = (No*)malloc(sizeof(No));
    novo_no->item = item;
    novo_no->next = lista->head; //atualiza cabeca
    lista->head = novo_no;
    lista->size++;
}

void lista_destruir(lista* lista) {
    No* atual = lista->head;
    while (atual != NULL) {
        No* proximo = atual->next;
        free(atual->item); // Libera o dado (o Compromisso*)
        free(atual); // Libera o nodo
        atual = proximo;
    }
    free(lista); // Libera a lista
}

void lista_destruir_superficial(lista* lista) {
    No* atual = lista->head;
    while (atual != NULL) {
        No* proximo = atual->next;
        // NÃO damos free(atual->item)
        free(atual);
        atual = proximo;
    }
    free(lista);
}

void* lista_get_item(lista* lista, int index) {
    if (index < 0 || index >= lista->size) return NULL;
    No* atual = lista->head;
    for (int i = 0; i < index; i++) {
        atual = atual->next;
    }
    return atual->item;
}

void ordena_lista(lista* lista, int (*comparar)(void* a, void* b)) {
    if (lista == NULL || lista->size <= 1) return;
    int troca; //flag de troca
    No* p_i;
    No* p_j = NULL;
    do {
        troca = 0;
        p_i = lista->head;
        while (p_i->next != p_j) {
            if (comparar(p_i->item, p_i->next->item) > 0) {
                // Troca os ponteiros
                void* temp = p_i->item;
                p_i->item = p_i->next->item;
                p_i->next->item = temp;
                troca = 1; // Marca que uma troca ocorreu
            }
            p_i = p_i->next;
        }
        p_j = p_i; // O último item já está na posição correta
    } while (troca); // Repete se houveram trocas
}