#define _XOPEN_SOURCE 700
#include "relatorios.h"
#include "../include/compromisso.h"
#include <time.h>    // Para comparar datas
#include <string.h>  // Para strcmp

/*
 * ===================================================================
 * FUNÇÕES AUXILIARES
 * ===================================================================
 */

long dataHoraParaTimestamp(Compromisso* c) {
    struct tm tm = {0};
    // "dd/mm/aaaa hh:mm"
    char buffer_datetime[20];
    sprintf(buffer_datetime, "%s %s", c->data, c->hora);
    
    // Converte a string para a struct tm
    strptime(buffer_datetime, "%d/%m/%Y %H:%M", &tm); 
    
    // Converte a struct tm para um timestamp (segundos desde 1970)
    return mktime(&tm);
}

/**
 * Verifica se dois compromissos conflitam no tempo.
 */
bool checaConflito(Compromisso* a, Compromisso* b) {
    long inicio_a = dataHoraParaTimestamp(a);
    // getDuracaoMinutos retorna minutos, precisamos converter para segundos
    long fim_a = inicio_a + (Compromisso_getDuracaoMinutos(a) * 60);

    long inicio_b = dataHoraParaTimestamp(b);
    long fim_b = inicio_b + (Compromisso_getDuracaoMinutos(b) * 60);

    // Fórmula de sobreposição:
    // (Início_A < Fim_B) E (Fim_A > Início_B)
    return (inicio_a < fim_b) && (fim_a > inicio_b);
}
void calcular_data_hora_fim(Compromisso* c, char* data_fim_buffer, char* hora_fim_buffer) {
    // Pega o timestamp (segundos) de início
    long inicio_ts = dataHoraParaTimestamp(c);
    
    // Pega a duração (em segundos)
    int duracao_seg = Compromisso_getDuracaoMinutos(c) * 60;
    
    // Calcula o timestamp final
    long fim_ts = inicio_ts + duracao_seg;
    
    // Converte o timestamp final de volta para 'struct tm'
    // (gmtime é usado para evitar problemas de fuso horário/DST)
    struct tm* tm_fim = localtime(&fim_ts);
    
    // Formata de volta para as strings de saída
    strftime(data_fim_buffer, 11, "%d/%m/%Y", tm_fim); // "dd/mm/aaaa\0"
    strftime(hora_fim_buffer, 6, "%H:%M", tm_fim);     // "hh:mm\0"
}

/**
 * Retorna < 0 se c1 ganha, > 0 se c2 ganha, 0 se empate
 * Esta função aplica as regras de desempate do PDF.
 */
int desempate(Compromisso* c1, Compromisso* c2) {
    // 1. Iniciar primeiro [cite: 48]
    long inicio_c1 = dataHoraParaTimestamp(c1);
    long inicio_c2 = dataHoraParaTimestamp(c2);
    if (inicio_c1 != inicio_c2) {
        return (int)(inicio_c1 - inicio_c2); // O menor (mais cedo) ganha
    }
    
    // 2. Tipo de compromisso (Reunião > Evento > Aula > Particular > Orientação) [cite: 49]
    // (Vamos atribuir pesos maiores para quem ganha)
    int peso_c1 = 0;
    int peso_c2 = 0;
    if (c1->tipo == REUNIAO) peso_c1 = 5;
    else if (c1->tipo == EVENTO) peso_c1 = 4;
    else if (c1->tipo == AULA) peso_c1 = 3;
    else if (c1->tipo == PARTICULAR) peso_c1 = 2;
    else if (c1->tipo == ORIENTACAO) peso_c1 = 1;

    if (c2->tipo == REUNIAO) peso_c2 = 5;
    else if (c2->tipo == EVENTO) peso_c2 = 4;
    else if (c2->tipo == AULA) peso_c2 = 3;
    else if (c2->tipo == PARTICULAR) peso_c2 = 2;
    else if (c2->tipo == ORIENTACAO) peso_c2 = 1;
    
    if (peso_c1 != peso_c2) {
        return peso_c2 - peso_c1; // O maior peso (menor retorno) ganha
    }

    // 3. Ordem alfabética da descrição [cite: 50]
    char desc_c1[256], desc_c2[256];
    Compromisso_getDescricao(c1, desc_c1);
    Compromisso_getDescricao(c2, desc_c2);
    
    return strcmp(desc_c1, desc_c2); // O menor (alfabético) ganha
}


/*
 * ===================================================================
 * FUNÇÕES DE ORDENAÇÃO
 * ===================================================================
 */

int comparar_por_data_hora_asc(void* a, void* b) {
    Compromisso* c1 = (Compromisso*)a;
    Compromisso* c2 = (Compromisso*)b;
    long time_c1 = dataHoraParaTimestamp(c1);
    long time_c2 = dataHoraParaTimestamp(c2);
    if (time_c1 < time_c2) return -1;
    if (time_c1 > time_c2) return 1;
    return 0;
}

int comparar_por_prioridade_desc(void* a, void* b) {
    Compromisso* c1 = (Compromisso*)a;
    Compromisso* c2 = (Compromisso*)b;
    int prio_c1 = Compromisso_calcularPrioridadeFinal(c1);
    int prio_c2 = Compromisso_calcularPrioridadeFinal(c2);
    return prio_c2 - prio_c1; // Decrescente
}

int comparar_por_duracao_asc(void* a, void* b) {
    Compromisso* c1 = (Compromisso*)a;
    Compromisso* c2 = (Compromisso*)b;
    int dur_c1 = Compromisso_getDuracaoMinutos(c1);
    int dur_c2 = Compromisso_getDuracaoMinutos(c2);
    return dur_c1 - dur_c2; // Crescente
}

int comparar_por_id_asc(void* a, void* b) {
    Compromisso* c1 = (Compromisso*)a;
    Compromisso* c2 = (Compromisso*)b;
    return c1->identificador - c2->identificador; // Crescente
}


/*
 * ===================================================================
 * 3. FUNÇÃO PRINCIPAL DE GERAÇÃO
 * ===================================================================
 */

void gerar_todos_os_relatorios(lista* listaDeCompromissos, int i, int j, int k, int m) {
    
    // 1. Criar as listas de destino (locais)
    lista* listaConfirmados = lista_criar();
    lista* listaAdiados = lista_criar();
    lista* listaCancelados = lista_criar();
    
    // 2. Lógica do Filtro (Loop N²)
    No* nodo_i = listaDeCompromissos->head;
    while (nodo_i != NULL) {
        Compromisso* c1 = (Compromisso*)nodo_i->item;
        bool c1_perdeu_conflito = false;
        
        No* nodo_j = listaDeCompromissos->head;
        while (nodo_j != NULL) {
            if (nodo_i == nodo_j) { // Não comparar consigo mesmo
                nodo_j = nodo_j->next;
                continue;
            }
            Compromisso* c2 = (Compromisso*)nodo_j->item;

            if (checaConflito(c1, c2)) {
                // HÁ UM CONFLITO!
                int prio_c1 = Compromisso_calcularPrioridadeFinal(c1);
                int prio_c2 = Compromisso_calcularPrioridadeFinal(c2);
                
                if (prio_c1 < prio_c2) {
                    c1_perdeu_conflito = true;
                    c1->identificador_conflito = c2->identificador;
                    break; // c1 perdeu, não precisa checar mais
                } else if (prio_c1 == prio_c2) {
                    // Empate, aplicar desempate
                    if (desempate(c1, c2) > 0) { // c1 perdeu o desempate
                        c1_perdeu_conflito = true;
                        c1->identificador_conflito = c2->identificador;
                        break;
                    }
                }
            }
            nodo_j = nodo_j->next;
        }

        // 3. Popular as listas de destino
        //    (Estamos apenas inserindo os ponteiros)
        if (c1_perdeu_conflito) {
            if (Compromisso_isAdiavel(c1)) {
                lista_inserir(listaAdiados, c1);
            } else {
                lista_inserir(listaCancelados, c1);
            }
        } else {
            lista_inserir(listaConfirmados, c1);
        }
        
        nodo_i = nodo_i->next;

    } // Fim do filtro

    // 4. Ordenar as listas
    ordena_lista(listaConfirmados, comparar_por_data_hora_asc);
    ordena_lista(listaAdiados, comparar_por_prioridade_desc);
    ordena_lista(listaCancelados, comparar_por_duracao_asc);
    ordena_lista(listaDeCompromissos, comparar_por_id_asc); // Lista completa
    // Em relatorio.c, dentro de gerar_todos_os_relatorios

    // ...
/*
     * ===================================================================
     * 5. ESCREVER OS 4 ARQUIVOS DE RELATÓRIO
     * ===================================================================
     */
    
    FILE* f_conf = fopen("relatconfirmados.txt", "w");
    FILE* f_adia = fopen("relatadiados.txt", "w");
    FILE* f_canc = fopen("relatcancelados.txt", "w");
    FILE* f_comp = fopen("relatcompromissos.txt", "w");

    // Buffers para strings
    char desc_buffer[256];
    char data_fim[11], hora_fim[6];
    
    No* nodo;

    // --- a) Escrever relatconfirmados.txt ---
    // <data> <hora>
    // <identificador>
    // <descrição>
    nodo = listaConfirmados->head;
    while(nodo != NULL) {
        Compromisso* c = (Compromisso*)nodo->item;
        Compromisso_getDescricao(c, desc_buffer);
        
        fprintf(f_conf, "%s %s\n", c->data, c->hora);
        fprintf(f_conf, "%06d\n", c->identificador); // Formato 000153 [cite: 82]
        fprintf(f_conf, "%s\n", desc_buffer);
        
        nodo = nodo->next;
        if (nodo != NULL) fprintf(f_conf, "\n"); // Linha em branco entre registros
    }
    
    // --- b) Escrever relatadiados.txt ---
    // <identificador>
    // <descrição>
    // <prioridade>
    // <identificador do compromisso que adiou este>
    nodo = listaAdiados->head;
    while(nodo != NULL) {
        Compromisso* c = (Compromisso*)nodo->item;
        Compromisso_getDescricao(c, desc_buffer);
        
        fprintf(f_adia, "%06d\n", c->identificador);
        fprintf(f_adia, "%s\n", desc_buffer);
        fprintf(f_adia, "%d\n", Compromisso_calcularPrioridadeFinal(c));
        fprintf(f_adia, "%06d\n", c->identificador_conflito);
        
        nodo = nodo->next;
        if (nodo != NULL) fprintf(f_adia, "\n");
    }

    // --- c) Escrever relatcancelados.txt ---
    // (Formato idêntico ao de adiados)
    nodo = listaCancelados->head;
    while(nodo != NULL) {
        Compromisso* c = (Compromisso*)nodo->item;
        Compromisso_getDescricao(c, desc_buffer);
        
        fprintf(f_canc, "%06d\n", c->identificador);
        fprintf(f_canc, "%s\n", desc_buffer);
        fprintf(f_canc, "%d\n", Compromisso_calcularPrioridadeFinal(c));
        fprintf(f_canc, "%06d\n", c->identificador_conflito);
        
        nodo = nodo->next;
        if (nodo != NULL) fprintf(f_canc, "\n");
    }

    // --- d) Escrever relatcompromissos.txt (Relatório Completo) ---
    // <identificador>: <descrição>
    // Início: <data> <hora>
    // Fim: <data fim> <hora fim>
    // Prioridade: <prioridade>
    nodo = listaDeCompromissos->head; // Usa a lista original (agora ordenada por ID)
    while(nodo != NULL) {
        Compromisso* c = (Compromisso*)nodo->item;
        Compromisso_getDescricao(c, desc_buffer);
        calcular_data_hora_fim(c, data_fim, hora_fim); // Usa a nova função
        
        fprintf(f_comp, "%06d: %s\n", c->identificador, desc_buffer);
        fprintf(f_comp, "Início: %s %s\n", c->data, c->hora);
        fprintf(f_comp, "Fim: %s %s\n", data_fim, hora_fim);
        fprintf(f_comp, "Prioridade: %d\n", Compromisso_calcularPrioridadeFinal(c));
        
        nodo = nodo->next;
        if (nodo != NULL) fprintf(f_comp, "\n");
    }

    // Fechar todos os arquivos
    fclose(f_conf);
    fclose(f_adia);
    fclose(f_canc);
    fclose(f_comp);

    /*
     * ===================================================================
     * 6. GERAR resultado.txt
     * ===================================================================
     */
     
    // Pegar os itens das listas JÁ ORDENADAS
    // (i, j, k, m foram passados como 0-based pelo main.c)
    
    // NÃO crie uma listaUnificada.
    
    Compromisso* item_i = (Compromisso*)lista_get_item(listaConfirmados, i);
    Compromisso* item_j = (Compromisso*)lista_get_item(listaAdiados, j);
    Compromisso* item_k = (Compromisso*)lista_get_item(listaCancelados, k);
    Compromisso* item_m = (Compromisso*)lista_get_item(listaDeCompromissos, m); // Este já estava certo
    
    int soma_duracoes = 0;
    
    // Somar as durações dos itens que existem
    if (item_i != NULL) soma_duracoes += Compromisso_getDuracaoMinutos(item_i);
    if (item_j != NULL) soma_duracoes += Compromisso_getDuracaoMinutos(item_j);
    if (item_k != NULL) soma_duracoes += Compromisso_getDuracaoMinutos(item_k);
    if (item_m != NULL) soma_duracoes += Compromisso_getDuracaoMinutos(item_m);
    
    // Escrever o resultado
    FILE* f_res = fopen("resultado.txt", "w");
    if (f_res) {
        fprintf(f_res, "%d", soma_duracoes);
        fclose(f_res);
    }
}
