// Acessar: https://tinyurl.com/socf2025-2a

/*
Como compilar em ambientes Unix:

1. Abrir terminal no diretório do código fonte
2. gcc -o roundrobin -Wall main.c
3. ./roundrobin

Como instalar GCC no Linux:
1. Abrir o terminal
2. Rodar os comandos: sudo apt update && sudo apt install gcc

Como instalar o GCC no Mac:
1. Abrir o terminal
2. brew install gcc

Como rodar o projeto no Windows:
1. Abrir o Visual Studio (Não o Visual Studio Code)
2. Criar novo projeto C/C++
3. Clicar em Build (Play verde)
*/ 

#include <stdio.h>
#include <stdbool.h>
#include <Windows.h>

#define QTDE_PROCESSOS 8
#define QUANTUM        2

typedef struct processo_t {
    int id;
    int tempo_execucao;
    bool terminou;
} processo_t;

void imprimir_processo(processo_t* p) {
    printf("Processo id=%d, tempo_execucao=%d, terminou=%d\n",
        p->id, p->tempo_execucao, p->terminou
    );
}

processo_t inicializar_processo(int id, int tempo_execucao) {
    processo_t ret = {
        .id=id,
        .tempo_execucao=tempo_execucao,
        .terminou=false
    };

    printf("[CRIADO] ");
    imprimir_processo(&ret);
    return ret;
}

void round_robin(processo_t* processos) {
    int processos_finalizados = 0;

    while(processos_finalizados < QTDE_PROCESSOS) {
        for(int i = 0; i < QTDE_PROCESSOS; i++) {
            processo_t p = processos[i];

            if(p.terminou) {
                continue;
            }

            if(p.tempo_execucao > 0) {
                p.tempo_execucao -= QUANTUM;
                printf("[EXECUTANDO] ");
                imprimir_processo(&p);
            }

            Sleep(1000);

            if(p.tempo_execucao <= 0) {
                p.terminou = true;
                processos_finalizados++;

                printf("[FINALIZADO] ");
                imprimir_processo(&p);
                continue;
            }
        }
    }
}

int main(int argc, char* argv[]) {
    processo_t processos[QTDE_PROCESSOS] = {
        inicializar_processo(1, 2), inicializar_processo(2, 4), 
        inicializar_processo(3, 5), inicializar_processo(4, 2),
        inicializar_processo(5, 6), inicializar_processo(6, 4),
        inicializar_processo(7, 2), inicializar_processo(8, 4),   
    };

    round_robin(processos);

    return 0;
}