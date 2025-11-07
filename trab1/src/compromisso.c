#include "compromisso.h"
#include "aula.h"
#include "orientacao.h"
#include "reuniao.h"
#include "evento.h"
#include "particular.h"

/*
* ===================================================================
* FUNÇÕES DE PREENCHER ATRIBUTOS BASE (COMUM) EM COMPROMISSO
* ===================================================================
*/

void preencher_base(Compromisso* c, int id, char* data, char* hora, int grau_p) {
    c->identificador = id; //identificador do compromisso
    strcpy(c->data, data); //data
    strcpy(c->hora, hora); //hora
    c->grau_de_prioridade = grau_p; //prioridade com base na tabela
    c->identificador_conflito = 0; //identificador do compromisso conflitante caso haja conflito
}

/*
* ===================================================================
* FUNÇÕES DE CRIAÇÃO DE COMPROMISSO
* ===================================================================
*/


// Função para criar aula
Compromisso* criar_aula(int id, char* data, char* hora, int grau_p, int duracao, char* disciplina, Nivel nivel) {
    Aula* a = (Aula*)malloc(sizeof(Aula)); //alocação de memoria do tipo aula
    preencher_base((Compromisso*)a, id, data, hora, grau_p); //preenchimento do compromisso base (comum a todos)
    //classificação e inserção do tipo na base de compromissos 
    a->base.tipo = AULA;
    //inserção da duração na base de compromissos
    a->duracao_min = duracao;
    //passando o nome da disciplina inserida como parametro para o compromisso base 
    strcpy(a->nome_da_disciplina, disciplina);
    //passando o nivel (turma) para o compromisso base
    a->nivel = nivel;
    return (Compromisso*)a;
}

// Função para criar orientação
Compromisso* criar_orientacao(int id, char* data, char* hora, int grau_p, int duracao, char* orientado, Nivel nivel, bool adiavel) {
    Orientacao* o = (Orientacao*)malloc(sizeof(Orientacao)); //alocação de memoria do tipo orientacao
    preencher_base((Compromisso*)o, id, data, hora, grau_p); //preenchimento do compromisso base (comum a todos)
    //classificação e inserção do tipo na base de compromissos 
    o->base.tipo = ORIENTACAO;
    //parametro atribuido se é adiável ou não (true se sim, false se não)
    o->adiavel = adiavel;
    //inserção da duração na base de compromissos
    o->duracao_min = duracao;
    //passando o nome do orientado inserido como parametro para o compromisso base 
    strcpy(o->nome_do_orientado, orientado);
    //passando o nivel (turma) para o compromisso base
    o->nivel = nivel;
    return (Compromisso*)o;
}

// Função para criar reunião
Compromisso* criar_reuniao(int id, char* data, char* hora, int grau_p, int duracao, bool adiavel) {
    Reuniao* r = (Reuniao*)malloc(sizeof(Reuniao));
    preencher_base((Compromisso*)r, id, data, hora, grau_p);
    
    r->base.tipo = REUNIAO;
    
    r->duracao_min = duracao;
    r->adiavel = adiavel;
    return (Compromisso*)r;
}

Compromisso* criar_evento(int id, char* data, char* hora, int grau_p, int duracao, char* nome_evento, char* local) {
    Evento* e = (Evento*)malloc(sizeof(Evento));
    preencher_base((Compromisso*)e, id, data, hora, grau_p);
    
    e->base.tipo = EVENTO;
    
    e->duracao_dias = duracao;
    strcpy(e->nome_do_evento, nome_evento);
    strcpy(e->local, local);
    return (Compromisso*)e;
}

Compromisso* criar_particular(int id, char* data, char* hora, int grau_p, int duracao, char* motivo, bool adiavel) {
    Particular* p = (Particular*)malloc(sizeof(Particular));
    preencher_base((Compromisso*)p, id, data, hora, grau_p);
    p->base.tipo = PARTICULAR;
    
    p->duracao_min = duracao;
    strcpy(p->motivo, motivo);
    p->adiavel = adiavel;
    return (Compromisso*)p;
}

//Descrição do compromisso segundo tabela
void Compromisso_getDescricao(Compromisso* c, char* buffer) {
    switch (c->tipo) {
        //Caso de aula: Aula de <nome da disciplina>
        case AULA: {
            Aula* a = (Aula*)c; // Cast para o tipo específico
            sprintf(buffer, "Aula de %s", a->nome_da_disciplina);
            break;
        }
        //Caso de orientação: Orientação de <nome do orientado>
        case ORIENTACAO: {
            Orientacao* o = (Orientacao*)c;
            sprintf(buffer, "Orientação de %s", o->nome_do_orientado);
            break;
        }
        //Caso de reunião: Reunião de Departamento
        case REUNIAO:
        strcpy(buffer, "Reunião de Departamento");
        break;
        //Caso de evento: <nome do evento>
        case EVENTO: {
            Evento* e = (Evento*)c;
            strcpy(buffer, e->nome_do_evento);
            break;
        }
        //Caso de particular: <motivo>
        case PARTICULAR: {
            Particular* p = (Particular*)c;
            strcpy(buffer, p->motivo);
            break;
        }
    }
}

int Compromisso_calcularPrioridadeFinal(Compromisso* c) {
    int fator = 0;
    int grau = c->grau_de_prioridade;
    bool adiavel = false; // Default
    
    switch (c->tipo) {
        case AULA:
            fator = 2; // 2x [cite: 24]
            adiavel = false; // "aulas e eventos nunca são adiáveis" [cite: 25]
            break;
        case ORIENTACAO:
            fator = 1; // 1x [cite: 24]
            adiavel = ((Orientacao*)c)->adiavel;
            break;
        case REUNIAO:
            fator = 4; // 4x [cite: 24]
            adiavel = ((Reuniao*)c)->adiavel;
            break;
        case EVENTO:
            fator = 3; // 3x [cite: 24]
            adiavel = false; // "aulas e eventos nunca são adiáveis" [cite: 25]
            break;
        case PARTICULAR:
            fator = 2; // 2x [cite: 24]
            adiavel = ((Particular*)c)->adiavel;
            break;
    }
    
    // Regra do +1x [cite: 26-27]
    if (c->tipo != AULA && c->tipo != EVENTO && !adiavel) {
        fator += 1; // "receber automaticamente +1x" [cite: 26]
    }
    
    return grau * fator;
}

bool Compromisso_isAdiavel(Compromisso* c) {
    switch (c->tipo) {
        case AULA:
        case EVENTO:
            return false; // "aulas e eventos nunca são adiáveis" [cite: 25]
        
        case ORIENTACAO:
            return ((Orientacao*)c)->adiavel;
            
        case REUNIAO:
            return ((Reuniao*)c)->adiavel;
            
        case PARTICULAR:
            return ((Particular*)c)->adiavel;
    }
    return false; // Default
}

int Compromisso_getDuracaoMinutos(Compromisso* c) {
    //análise de tipo de duração para caso em dias ser convertido
    switch (c->tipo) {
        //caso aula - nada a ser feito
        case AULA:
            return ((Aula*)c)->duracao_min;
        //caso orientação - nada a ser feito
        case ORIENTACAO:
            return ((Orientacao*)c)->duracao_min;
        //caso reunião - nada a ser feito
        case REUNIAO:
            return ((Reuniao*)c)->duracao_min;
        //caso particular - nada a ser feito
        case PARTICULAR:
            return ((Particular*)c)->duracao_min;
        //caso evento - conversão de dias para minutos
        case EVENTO:
            return ((Evento*)c)->duracao_dias * 24 * 60;
    }
    return 0; // Default
}