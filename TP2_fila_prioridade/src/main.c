/*Fila virtual de restaurante. Prioridade: 0 a 59 anos vale 59, a partir de
 * 60 anos vale a idade; empates seguem a ordem de chegada.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "entrada.h"
#include "fila.h"
#include "../tests/testes.h"

static void mostrar_menu(void)
{
    printf("\n1) Incluir cliente\n");
    printf("2) Chamar proximo\n");
    printf("3) Listar fila por prioridade\n");
    printf("4) Quantos estao a frente de <nome>\n");
    printf("0) Sair\n");
}

static void acao_incluir(Fila *f, const Data *hoje)
{
    char linha[MAX_LINHA];
    char nome[MAX_LINHA];
    Data nasc;
    Cliente *c;

    if (!ler_linha("Nome: ", linha, sizeof linha)) {
        return;
    }
    aparar(linha);
    compactar_espacos(linha);
    if (linha[0] == '\0') {
        printf("[ERRO] O nome nao pode ser vazio.\n");
        return;
    }
    if (strlen(linha) >= MAX_NOME) {
        printf("[ERRO] Nome muito longo (maximo de %d caracteres).\n", MAX_NOME - 1);
        return;
    }
    snprintf(nome, sizeof nome, "%s", linha);

    if (!ler_linha("Nascimento (AAAA-MM-DD): ", linha, sizeof linha)) {
        return;
    }
    aparar(linha);
    if (!parse_data(linha, &nasc)) {
        printf("[ERRO] Data invalida. Use AAAA-MM-DD com uma data existente (ano >= %d).\n", ANO_MINIMO);
        return;
    }
    if (comparar_datas(&nasc, hoje) > 0) {
        printf("[ERRO] A data de nascimento nao pode estar no futuro.\n");
        return;
    }

    c = criar_cliente(nome, &nasc, hoje);
    if (c == NULL || !fila_inserir(f, c)) {
        free(c);
        printf("[ERRO] Memoria insuficiente para incluir o cliente.\n");
        return;
    }
    printf("[OK] %s (%d anos) incluido(a) com prioridadeIdade=%d\n",
           c->nome, c->idade, c->prioridadeIdade);
}

static void acao_chamar_proximo(Fila *f)
{
    Cliente *c = fila_remover(f);

    if (c == NULL) {
        printf("A fila esta vazia: ninguem para chamar.\n");
        return;
    }
    printf("Chamado: %s, %d (prio %d)\n", c->nome, c->idade, c->prioridadeIdade);
    printf("  posicao anterior: 1o da fila (indice 1 do heap) | chegada n. %ld\n",
           c->ordemChegada + 1);
    free(c);
}

static void acao_listar(const Fila *f)
{
    Cliente **ordem;
    char nasc[16];
    int i;

    if (f->tam_heap == 0) {
        printf("A fila esta vazia.\n");
        return;
    }
    ordem = (Cliente **)malloc(f->tam_heap * sizeof(Cliente *));
    if (ordem == NULL || !fila_obter_ordem(f, ordem)) {
        free(ordem);
        printf("[ERRO] Memoria insuficiente para listar a fila.\n");
        return;
    }
    for (i = 0; i < f->tam_heap; i++) {
        data_para_texto(&ordem[i]->nascimento, nasc, sizeof nasc);
        printf("%d) %s | nasc. %s | %d anos | prio %d\n",
               i + 1, ordem[i]->nome, nasc, ordem[i]->idade, ordem[i]->prioridadeIdade);
    }
    free(ordem);
}

static void acao_quantos_a_frente(const Fila *f)
{
    char linha[MAX_LINHA];
    Cliente *alvo;

    if (!ler_linha("Nome: ", linha, sizeof linha)) {
        return;
    }
    aparar(linha);
    compactar_espacos(linha);
    if (linha[0] == '\0') {
        printf("[ERRO] O nome nao pode ser vazio.\n");
        return;
    }
    alvo = fila_buscar_por_nome(f, linha);
    if (alvo == NULL) {
        printf("[ERRO] Cliente \"%s\" nao encontrado na fila.\n", linha);
        return;
    }
    printf("Pessoas a frente: %d\n", fila_quantos_a_frente(f, alvo));
}

int main(int argc, char *argv[])
{
    Fila fila;
    Data hoje;
    char linha[MAX_LINHA];
    char *fim;
    long opcao;
    int i;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--teste") == 0) {
            return executar_testes();
        }
        if (strcmp(argv[i], "--eco") == 0) {
            entrada_definir_eco(1);
        }
    }

    if (!fila_iniciar(&fila)) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        return 1;
    }

    printf("=== Fila Virtual do Restaurante ===\n");
    hoje = ler_data_atual();
    printf("Data atual considerada: %04d-%02d-%02d\n", hoje.ano, hoje.mes, hoje.dia);

    for (;;) {
        mostrar_menu();
        if (!ler_linha("> ", linha, sizeof linha)) {
            printf("\n");
            break;
        }
        aparar(linha);
        opcao = strtol(linha, &fim, 10);
        if (linha[0] == '\0' || *fim != '\0') {
            printf("[ERRO] Opcao invalida.\n");
            continue;
        }
        if (opcao == 0) {
            break;
        }
        switch (opcao) {
            case 1: acao_incluir(&fila, &hoje); break;
            case 2: acao_chamar_proximo(&fila); break;
            case 3: acao_listar(&fila);         break;
            case 4: acao_quantos_a_frente(&fila); break;
            default: printf("[ERRO] Opcao invalida.\n"); break;
        }
    }

    fila_liberar(&fila);
    printf("Ate logo!\n");
    return 0;
}
