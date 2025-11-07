#ifndef RELATORIOS_H // Corrigido (era UTILS_H)
#define RELATORIOS_H

#include "../include/lista.h" // Precisa saber o que é 'lista'

/**
 * Função principal que executa toda a lógica de filtro,
 * ordenação e geração dos 4 relatórios de saída.
 */
void gerar_todos_os_relatorios(
    lista* listaDeCompromissos, // A lista principal lida do main
    int i, // índice 0-based para o resultado.txt
    int j, // índice 0-based para o resultado.txt
    int k, // índice 0-based para o resultado.txt
    int m  // índice 0-based para o resultado.txt
);

#endif