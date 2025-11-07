#include <stdio.h>
#include <stdlib.h>

#include "../include/lista.h"
#include "../include/evento.h"
#include "../include/compromisso.h"
#include "../include/reuniao.h"
#include "../include/aula.h"
#include "../include/particular.h"
#include "../include/orientacao.h"
#include "../include/relatorios.h"

bool string_para_bool(char* str) {
    return strcmp(str, "true") == 0;
}

//conversao de string para o tipo nivel
Nivel string_para_nivel(char* str) {
    if (strcmp(str, "Graduação") == 0) return Graduação;
    if (strcmp(str, "Especialização") == 0) return Especialização;
    if (strcmp(str, "Mestrado") == 0) return Mestrado;
    
    // Padrão, caso algo dê errado
    return Graduação;
}

int main() {
    printf("Sistema de agenda iniciado\n");
    // 1. Criar a lista principal de compromissos
    lista* listaDeCompromissos = lista_criar();

    // 2. Abrir o arquivo de agenda para leitura
    FILE* f = fopen("agenda.txt", "r");
    if (f == NULL) {
        perror("Erro ao abrir agenda.txt");
        return 1;
    }

    // Buffer para ler linhas
    char buffer[256];

    // Variáveis temporárias para guardar os dados lidos
    char data[11], hora[6], adiavel_str[10];
    //char linha_multi_uso[256]; // Para nomes, disciplinas, etc.
    char nivel_str[51];
    char local[51], assunto[51], motivo[51];
    int duracao, grau_p;

    // 3. Loop principal de leitura do arquivo
    while (fgets(buffer, 256, f) != NULL) {
        
        // Remove a quebra de linha '\n' do fim da linha
        buffer[strcspn(buffer, "\n")] = 0;

        // Ignora as linhas em branco entre os registros
        if (strlen(buffer) == 0) {
            continue;
        }

        // --- Início de um novo registro ---
        char tipo_char = buffer[0];
        int id = atoi(buffer + 1); // Converte "00153" para 153
        
        Compromisso* novoCompromisso = NULL;

        // Máquina de estados para ler o tipo de compromisso
        switch (tipo_char) {
            
            case 'A': { // AULA [cite: 62]
                char disciplina[51];
                
                // <data> <hora>
                fgets(buffer, 256, f); sscanf(buffer, "%s %s", data, hora);
                // <duração>
                fgets(buffer, 256, f); duracao = atoi(buffer);
                // <nome da disciplina>
                fgets(disciplina, 51, f); disciplina[strcspn(disciplina, "\n")] = 0;
                // <Nivel>
                fgets(nivel_str, 51, f); nivel_str[strcspn(nivel_str, "\n")] = 0;
                // <grau de prioridade>
                fgets(buffer, 256, f); grau_p = atoi(buffer);
                
                // Chama o construtor
                novoCompromisso = (Compromisso*)criar_aula(id, data, hora, grau_p, duracao, disciplina, string_para_nivel(nivel_str));
                break;
            }

            case 'O': { // ORIENTAÇÃO [cite: 62]
                char orientado[51];
                // Ignora as linhas de defesa, pois não estão na struct
                char linha_defesa_descartada[51];

                // <data> <hora>
                fgets(buffer, 256, f); sscanf(buffer, "%s %s", data, hora);
                // <duração>
                fgets(buffer, 256, f); duracao = atoi(buffer);
                // <adiável>
                fgets(adiavel_str, 10, f); adiavel_str[strcspn(adiavel_str, "\n")] = 0;
                // <nome do orientado>
                fgets(orientado, 51, f); orientado[strcspn(orientado, "\n")] = 0;
                // <Nivel>
                fgets(nivel_str, 51, f); nivel_str[strcspn(nivel_str, "\n")] = 0;
                // <data da defesa> <hora da defesa> (Lê e descarta)
                fgets(linha_defesa_descartada, 51, f);
                // <grau de prioridade>
                fgets(buffer, 256, f); grau_p = atoi(buffer);
                
                // Chama o construtor
                novoCompromisso = (Compromisso*)criar_orientacao(id, data, hora, grau_p, duracao, orientado, string_para_nivel(nivel_str), string_para_bool(adiavel_str));
                break;
            }

            case 'R': { // REUNIÃO [cite: 62]
                // <data> <hora>
                fgets(buffer, 256, f); sscanf(buffer, "%s %s", data, hora);
                // <duração>
                fgets(buffer, 256, f); duracao = atoi(buffer);
                // <adiável>
                fgets(adiavel_str, 10, f); adiavel_str[strcspn(adiavel_str, "\n")] = 0;
                // <assunto> (pode ter espaços)
                fgets(assunto, 51, f); assunto[strcspn(assunto, "\n")] = 0;
                // <grau de prioridade>
                fgets(buffer, 256, f); grau_p = atoi(buffer);
                
                // Chama o construtor
                novoCompromisso = (Compromisso*)criar_reuniao(id, data, hora, grau_p, duracao, string_para_bool(adiavel_str));
                break;
            }

            case 'E': { // EVENTO [cite: 62]
                char nome_evento[51];
                // <data> <hora>
                fgets(buffer, 256, f); sscanf(buffer, "%s %s", data, hora);
                // <duração> (em DIAS)
                fgets(buffer, 256, f); duracao = atoi(buffer);
                // <nome do evento> (pode ter espaços)
                fgets(nome_evento, 51, f); nome_evento[strcspn(nome_evento, "\n")] = 0;
                // <local> (pode ter espaços)
                fgets(local, 51, f); local[strcspn(local, "\n")] = 0;
                // <grau de prioridade>
                fgets(buffer, 256, f); grau_p = atoi(buffer);

                // Chama o construtor
                novoCompromisso = (Compromisso*)criar_evento(id, data, hora, grau_p, duracao, nome_evento, local);
                break;
            }

            case 'P': { // PARTICULAR [cite: 62]
                // <data> <hora>
                fgets(buffer, 256, f); sscanf(buffer, "%s %s", data, hora);
                // <duração>
                fgets(buffer, 256, f); duracao = atoi(buffer);
                // <adiável>
                fgets(adiavel_str, 10, f); adiavel_str[strcspn(adiavel_str, "\n")] = 0;
                // <motivo> (pode ter espaços)
                fgets(motivo, 51, f); motivo[strcspn(motivo, "\n")] = 0;
                // <local> (pode ter espaços)
                fgets(local, 51, f); local[strcspn(local, "\n")] = 0;
                // <grau de prioridade>
                fgets(buffer, 256, f); grau_p = atoi(buffer);
                
                // (Presumindo que você ajustou criar_particular para aceitar 'adiavel' e 'local')
                novoCompromisso = (Compromisso*)criar_particular(id, data, hora, grau_p, duracao, motivo, string_para_bool(adiavel_str));
                break;
            }

        } // fim do switch

        // Se um compromisso foi criado, adicione-o à lista
        if (novoCompromisso != NULL) {
            lista_inserir(listaDeCompromissos, novoCompromisso);
        }

    } // fim do while(fgets)

    fclose(f);
    printf("Leitura de agenda.txt concluída. %d compromissos lidos.\n", listaDeCompromissos->size);

    /*
     * ===================================================================
     * ETAPAS FUTURAS (A implementar)
     * ===================================================================
     */

    // 4. Ler posicoes.txt para i, j, k, m
    int i, j, k, m;
    FILE* pos_file = fopen("posicoes.txt", "r");
    if (pos_file == NULL) {
        perror("Erro ao abrir posicoes.txt");
        // Destrói a lista principal antes de sair
        lista_destruir(listaDeCompromissos);
        return 1;
    }
    fscanf(pos_file, "%d", &i);
    fscanf(pos_file, "%d", &j);
    fscanf(pos_file, "%d", &k);
    fscanf(pos_file, "%d", &m);
    fclose(pos_file);

    gerar_todos_os_relatorios(listaDeCompromissos, i - 1, j - 1, k - 1, m - 1);

    // 5. Lógica de Conflitos
    //    (Iterar sobre a lista, comparar datas, popular listas de confirmados/adiados/cancelados)

    // 6. Gerar Relatórios
    //    (Chamar ordena_lista() com a função de comparação correta e escrever nos arquivos)

    // 7. Gerar resultado.txt
    //    (Pegar os itens i, j, k, m das listas ordenadas e somar durações)


    // 8. Limpar memória
    lista_destruir(listaDeCompromissos);
    
    printf("Sistema de agenda finalizado.\n");
    return 0;
}
