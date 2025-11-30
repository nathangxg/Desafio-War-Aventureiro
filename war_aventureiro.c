#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
    Struct Territorio:
    Representa um território do jogo WAR.
    Cada território possui:
        - nome
        - cor do exército
        - tropas
*/
typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/*
    Função: cadastrarTerritorios
    Objetivo: preencher os dados dos territórios usando ponteiros.
*/
void cadastrarTerritorios(Territorio* mapa, int qtd) {
    for (int i = 0; i < qtd; i++) {
        printf("\n--- Cadastro do Territorio %d ---\n", i + 1);

        printf("Nome do territorio: ");
        scanf("%s", mapa[i].nome);

        printf("Cor do exercito: ");
        scanf("%s", mapa[i].cor);

        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].tropas);
    }
}

/*
    Função: exibirMapa
    Objetivo: mostrar todos os territórios cadastrados.
*/
void exibirMapa(Territorio* mapa, int qtd) {
    printf("\n===== MAPA ATUAL =====\n");
    for (int i = 0; i < qtd; i++) {
        printf("\nTerritorio %d:\n", i + 1);
        printf("Nome: %s\n", mapa[i].nome);
        printf("Cor: %s\n", mapa[i].cor);
        printf("Tropas: %d\n", mapa[i].tropas);
    }
}

/*
    Função: atacar
    Objetivo: simular ataque entre 2 territórios.
    - Cada lado joga um dado (1 a 6)
    - Quem tirar maior valor vence
    - Se atacante vencer: defensor muda de cor e perde metade das tropas
    - Se defensor vencer: atacante perde 1 tropa
*/
void atacar(Territorio* atacante, Territorio* defensor) {

    if (strcmp(atacante->cor, defensor->cor) == 0) {
        printf("\nErro: nao pode atacar um territorio da mesma cor!\n");
        return;
    }

    if (atacante->tropas <= 1) {
        printf("\nO atacante precisa ter mais de 1 tropa para atacar!\n");
        return;
    }

    int dadoAtacante = (rand() % 6) + 1;
    int dadoDefensor = (rand() % 6) + 1;

    printf("\n>>> Ataque iniciado!\n");
    printf("%s (Atacante) rolou: %d\n", atacante->nome, dadoAtacante);
    printf("%s (Defensor) rolou: %d\n", defensor->nome, dadoDefensor);

    if (dadoAtacante > dadoDefensor) {
        printf("\nO atacante venceu!\n");

        strcpy(defensor->cor, atacante->cor);

        defensor->tropas /= 2;

        atacante->tropas -= 1;

        printf("O territorio %s agora pertence a '%s'.\n",
               defensor->nome, defensor->cor);
    } else {
        printf("\nO defensor venceu!\n");

        atacante->tropas -= 1;

        printf("O atacante perdeu 1 tropa.\n");
    }
}

/*
    Função: liberarMemoria
    Objetivo: liberar o vetor alocado dinamicamente.
*/
void liberarMemoria(Territorio* mapa) {
    free(mapa);
}

int main() {
    srand(time(NULL));

    int qtd;

    printf("Quantos territorios deseja cadastrar? ");
    scanf("%d", &qtd);

    Territorio* mapa = (Territorio*) calloc(qtd, sizeof(Territorio));

    if (mapa == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    cadastrarTerritorios(mapa, qtd);

    int opcao;
    do {
        printf("\n=== MENU ===\n");
        printf("[1] Exibir mapa\n");
        printf("[2] Atacar\n");
        printf("[0] Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            exibirMapa(mapa, qtd);
        }
        else if (opcao == 2) {
            exibirMapa(mapa, qtd);

            int a, d;
            printf("\nEscolha o numero do territorio atacante: ");
            scanf("%d", &a);

            printf("Escolha o numero do territorio defensor: ");
            scanf("%d", &d);

            if (a < 1 || a > qtd || d < 1 || d > qtd) {
                printf("Indice invalido!\n");
                continue;
            }

            atacar(&mapa[a - 1], &mapa[d - 1]);
        }

    } while (opcao != 0);

    liberarMemoria(mapa);

    printf("\nMemoria liberada. Encerrando o jogo...\n");

    return 0;
}
