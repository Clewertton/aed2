/* Testes automaticos do TP2, com data atual fixa em 2025-10-28. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "testes.h"
#include "../src/data.h"
#include "../src/fila.h"

static int testes_total = 0;
static int testes_falhas = 0;

#define CHECK(cond, desc)                                           \
    do {                                                            \
        testes_total++;                                             \
        if (cond) {                                                 \
            printf("  [PASS] %s\n", desc);                          \
        } else {                                                    \
            testes_falhas++;                                        \
            printf("  [FAIL] %s (linha %d)\n", desc, __LINE__);     \
        }                                                           \
    } while (0)

static const Data HOJE_TESTE = {2025, 10, 28};

static Cliente *cli(const char *nome, const char *nasc)
{
    Data d;

    if (!parse_data(nasc, &d)) {
        fprintf(stderr, "dados de teste invalidos: %s\n", nasc);
        exit(2);
    }
    return criar_cliente(nome, &d, &HOJE_TESTE);
}

static int ordem_valida(const Cliente *ant, const Cliente *c)
{
    return (ant->prioridadeIdade > c->prioridadeIdade) ||
           (ant->prioridadeIdade == c->prioridadeIdade &&
            ant->ordemChegada < c->ordemChegada);
}

static void teste_datas_e_idade(void)
{
    Data d;
    Data hoje = HOJE_TESTE;
    Data n1 = {1950, 3, 12}, n2 = {1992, 7, 1}, n3 = {2000, 10, 29};
    Data n4 = {2000, 10, 28}, n5 = {2000, 2, 29};
    Data h1 = {2025, 2, 28}, h2 = {2025, 3, 1};

    printf("\n[Datas, idade e prioridade]\n");
    CHECK(parse_data("2024-02-29", &d), "aceita 29/02 de ano bissexto");
    CHECK(!parse_data("2023-02-29", &d), "rejeita 29/02 de ano nao bissexto");
    CHECK(!parse_data("2025-13-01", &d), "rejeita mes 13");
    CHECK(!parse_data("2025-00-10", &d), "rejeita mes 0");
    CHECK(!parse_data("2025-04-31", &d), "rejeita 31 de abril");
    CHECK(!parse_data("2025-1-10", &d), "rejeita formato sem zero a esquerda");
    CHECK(!parse_data("25-10-2025", &d), "rejeita formato DD-MM-AAAA");
    CHECK(!parse_data("abcd-ef-gh", &d), "rejeita texto nao numerico");
    CHECK(!parse_data("1899-12-31", &d), "rejeita ano anterior a 1900");
    CHECK(calcular_idade(&n1, &hoje) == 75, "1950-03-12 em 2025-10-28 = 75 anos");
    CHECK(calcular_idade(&n2, &hoje) == 33, "1992-07-01 em 2025-10-28 = 33 anos");
    CHECK(calcular_idade(&n3, &hoje) == 24, "aniversario amanha: ainda nao completou");
    CHECK(calcular_idade(&n4, &hoje) == 25, "aniversario hoje: ja completou");
    CHECK(calcular_idade(&n5, &h1) == 24, "nascido em 29/02, em 28/02 de ano comum = 24");
    CHECK(calcular_idade(&n5, &h2) == 25, "nascido em 29/02, em 01/03 de ano comum = 25");
    CHECK(calcular_prioridade_idade(0) == 59, "0 anos -> prioridade 59");
    CHECK(calcular_prioridade_idade(59) == 59, "59 anos -> prioridade 59");
    CHECK(calcular_prioridade_idade(60) == 60, "60 anos -> prioridade 60");
    CHECK(calcular_prioridade_idade(99) == 99, "99 anos -> prioridade 99");
    CHECK(nomes_iguais("joao souza", "Joao Souza"), "comparacao de nomes ignora maiusculas");
    CHECK(!nomes_iguais("Ana", "Anaa"), "nomes diferentes nao sao iguais");
}

static void teste_ordem_e_prioridade(void)
{
    Fila f;
    Cliente *c;
    const char *esperado[] = {"Zeca", "Maria", "Ana", "Joao", "Pedro"};
    int i, ok = 1;

    printf("\n[Ordem de prioridade]\n");
    fila_iniciar(&f);
    fila_inserir(&f, cli("Joao", "1992-07-01"));   /* 33 anos -> 59 */
    fila_inserir(&f, cli("Maria", "1950-03-12"));  /* 75 */
    fila_inserir(&f, cli("Pedro", "2000-01-01"));  /* 25 anos -> 59 */
    fila_inserir(&f, cli("Ana", "1963-05-05"));    /* 62 */
    fila_inserir(&f, cli("Zeca", "1945-01-01"));   /* 80 */

    CHECK(f.tam_heap == 5, "5 clientes na fila");
    CHECK(strcmp(f.A[1]->nome, "Zeca") == 0, "o topo do heap e o mais velho (80 anos)");
    CHECK(fila_eh_heap_valido(&f), "propriedade do heap valida apos insercoes");
    for (i = 0; i < 5; i++) {
        c = fila_remover(&f);
        if (c == NULL || strcmp(c->nome, esperado[i]) != 0) {
            ok = 0;
        }
        free(c);
    }
    CHECK(ok, "ordem de saida: Zeca, Maria, Ana, Joao, Pedro");
    CHECK(fila_remover(&f) == NULL, "remover de fila vazia devolve NULL");
    fila_liberar(&f);
}

static void teste_estabilidade(void)
{
    Fila f;
    Cliente *ant = NULL, *c;
    char nome[32];
    int i, ok = 1, total = 0;

    printf("\n[Estabilidade por ordem de chegada]\n");
    fila_iniciar(&f);
    for (i = 0; i < 60; i++) {
        snprintf(nome, sizeof nome, "C%d", i);
        /* a cada 3 clientes entra um idoso (75 anos); os demais tem 25 */
        fila_inserir(&f, cli(nome, (i % 3 == 0) ? "1950-01-01" : "2000-01-01"));
    }
    while ((c = fila_remover(&f)) != NULL) {
        total++;
        if (ant != NULL) {
            if (!ordem_valida(ant, c)) {
                ok = 0;
            }
            free(ant);
        }
        ant = c;
    }
    free(ant);
    CHECK(total == 60, "os 60 clientes sairam da fila");
    CHECK(ok, "mesma prioridade sai por ordem de chegada; idosos antes dos demais");
    fila_liberar(&f);
}

static void teste_listagem_nao_destrutiva(void)
{
    Fila f;
    Cliente *snap[6];
    Cliente *ordem[5];
    Cliente *c;
    const char *esperado[] = {"Zeca", "Maria", "Ana", "Joao", "Pedro"};
    int i, ok_lista = 1, ok_saida = 1;

    printf("\n[Listagem nao altera a fila]\n");
    fila_iniciar(&f);
    fila_inserir(&f, cli("Joao", "1992-07-01"));
    fila_inserir(&f, cli("Maria", "1950-03-12"));
    fila_inserir(&f, cli("Pedro", "2000-01-01"));
    fila_inserir(&f, cli("Ana", "1963-05-05"));
    fila_inserir(&f, cli("Zeca", "1945-01-01"));
    memcpy(snap, f.A, 6 * sizeof(Cliente *));

    CHECK(fila_obter_ordem(&f, ordem), "obter ordem sem erro");
    for (i = 0; i < 5; i++) {
        if (strcmp(ordem[i]->nome, esperado[i]) != 0) {
            ok_lista = 0;
        }
    }
    CHECK(ok_lista, "listagem do maior para o menor");
    CHECK(f.tam_heap == 5, "tamanho do heap inalterado apos listar");
    CHECK(memcmp(snap, f.A, 6 * sizeof(Cliente *)) == 0, "vetor do heap inalterado apos listar");
    for (i = 0; i < 5; i++) {
        c = fila_remover(&f);
        if (c == NULL || strcmp(c->nome, esperado[i]) != 0) {
            ok_saida = 0;
        }
        free(c);
    }
    CHECK(ok_saida, "remocoes apos listar continuam corretas");
    fila_liberar(&f);
}

static void teste_quantos_a_frente(void)
{
    Fila f;
    Cliente *c;

    printf("\n[Consulta: quantos a frente]\n");
    fila_iniciar(&f);
    fila_inserir(&f, cli("Maria", "1950-03-12"));  /* 75 */
    fila_inserir(&f, cli("Joao", "1992-07-01"));   /* 59 */
    c = fila_buscar_por_nome(&f, "Joao");
    CHECK(c != NULL && fila_quantos_a_frente(&f, c) == 1, "exemplo do enunciado: Joao tem 1 a frente");
    c = fila_buscar_por_nome(&f, "Maria");
    CHECK(c != NULL && fila_quantos_a_frente(&f, c) == 0, "Maria (topo) tem 0 a frente");
    CHECK(fila_buscar_por_nome(&f, "Inexistente") == NULL, "nome inexistente nao e encontrado");
    fila_liberar(&f);

    /* homonimos: vale o que esta mais a frente na fila */
    fila_iniciar(&f);
    fila_inserir(&f, cli("Pedro", "1995-01-01"));
    fila_inserir(&f, cli("Ana", "1996-01-01"));
    fila_inserir(&f, cli("Ana", "1997-01-01"));
    c = fila_buscar_por_nome(&f, "ana");
    CHECK(c != NULL && c->ordemChegada == 1, "homonimos: pega a Ana que esta primeiro na fila");
    CHECK(c != NULL && fila_quantos_a_frente(&f, c) == 1, "a primeira Ana tem 1 pessoa a frente (Pedro)");
    fila_liberar(&f);

    fila_iniciar(&f);
    fila_inserir(&f, cli("Maria", "2000-01-01"));  /* 59 */
    fila_inserir(&f, cli("Maria", "1950-01-01"));  /* 75: fica na frente */
    c = fila_buscar_por_nome(&f, "Maria");
    CHECK(c != NULL && c->idade == 75, "homonimos: a Maria idosa e a primeira da fila");
    CHECK(c != NULL && fila_quantos_a_frente(&f, c) == 0, "e tem 0 pessoas a frente");
    fila_liberar(&f);
}

static void teste_aleatorio(void)
{
    Fila f;
    Cliente *ant = NULL, *c;
    char nome[32];
    int i, ok_insercao = 1, ok_remocao = 1, total = 0;

    printf("\n[Teste aleatorio: 2000 insercoes e remocoes]\n");
    srand(12345);
    fila_iniciar(&f);
    for (i = 0; i < 2000; i++) {
        Data nasc;
        int idade = rand() % 101;

        nasc.ano = HOJE_TESTE.ano - idade;
        nasc.mes = 1;
        nasc.dia = 1;
        snprintf(nome, sizeof nome, "R%d", i);
        fila_inserir(&f, criar_cliente(nome, &nasc, &HOJE_TESTE));
        if (!fila_eh_heap_valido(&f)) {
            ok_insercao = 0;
        }
    }
    CHECK(f.tam_heap == 2000, "2000 clientes inseridos (o vetor cresceu sozinho)");
    CHECK(ok_insercao, "propriedade do heap valida apos cada insercao");
    while ((c = fila_remover(&f)) != NULL) {
        total++;
        if (!fila_eh_heap_valido(&f)) {
            ok_remocao = 0;
        }
        if (ant != NULL) {
            if (!ordem_valida(ant, c)) {
                ok_remocao = 0;
            }
            free(ant);
        }
        ant = c;
    }
    free(ant);
    CHECK(total == 2000, "os 2000 clientes foram removidos");
    CHECK(ok_remocao, "remocoes em ordem nao crescente de chave e heap valido");
    fila_liberar(&f);
}

int executar_testes(void)
{
    printf("=== Testes do TP2 (data atual fixa: 2025-10-28) ===\n");
    teste_datas_e_idade();
    teste_ordem_e_prioridade();
    teste_estabilidade();
    teste_listagem_nao_destrutiva();
    teste_quantos_a_frente();
    teste_aleatorio();
    printf("\nResultado: %d verificacoes, %d falha(s).\n", testes_total, testes_falhas);
    return (testes_falhas == 0) ? 0 : 1;
}
