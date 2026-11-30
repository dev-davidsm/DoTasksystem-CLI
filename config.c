#include "config.h"
#include <stdio.h>
#include "lista.h"
#include "validacao.h"

const char *corStatus(char status) {
    switch (status) {
        case 'C': return COR_VERDE;
        case 'A': return COR_VERMELHO;
        default:  return COR_AMARELO;
    }
}

void atualizarStatus(TAREFA *t) {
    if (t->status == 'P' && estaAtrasada(t)) {
        t->status = 'A';
    }
}

void sanitizarDescricao(char *desc) {
    for (int i = 0; desc[i] != '\0'; i++) {
        if (desc[i] == '|') {
            desc[i] = '-';
        }
    }
}

void aguardarEnter() {
    printf("\nAperte ENTER para voltar ao menu inicial...");
    fflush(stdout);

    int tecla;
    do {
        tecla = getchar();
    } while (tecla != '\n' && tecla != EOF);
}

void limparTela() {
    printf("\033[2J\033[H");
    fflush(stdout);
}

int limparBuffer() {
    int c;
    int temLixo = 0;

    while ((c = getchar()) != '\n' && c != EOF) {
        if (c != ' ') {
            temLixo = 1;
        }
    }

    return temLixo;
}