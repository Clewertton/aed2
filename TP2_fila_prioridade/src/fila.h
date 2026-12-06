/* Cliente, chave de prioridade e fila de prioridades (heap de maxima). */
#ifndef FILA_H
#define FILA_H

#include "data.h"

#define MAX_NOME           100
#define CAPACIDADE_INICIAL 16

/* Heap em vetor indexado a partir de 1. */
#define PARENT(i) ((i) / 2)
#define LEFT(i)   (2 * (i))
#define RIGHT(i)  (2 * (i) + 1)

typedef struct {
    char nome[MAX_NOME];
    Data nascimento;
    int  idade;
    int  prioridadeIdade;
    long ordemChegada;
} Cliente;

typedef struct {
    Cliente **A;         /* heap: A[1..tam_heap] */
    int tam_heap;
    int capacidade;
    long proximaChegada;
} Fila;

Cliente *criar_cliente(const char *nome, const Data *nasc, const Data *hoje);
/* Positivo se a tem mais prioridade que b, negativo se tem menos, zero se igual. */
int comparar_chaves(const Cliente *a, const Cliente *b);

int      fila_iniciar(Fila *f);
int      fila_inserir(Fila *f, Cliente *c);
Cliente *fila_remover(Fila *f);   /* o chamador libera o cliente com free() */
void     fila_liberar(Fila *f);
/* Preenche saida[0..tam_heap-1] do maior para o menor, sem alterar a fila. */
int      fila_obter_ordem(const Fila *f, Cliente **saida);
int      nomes_iguais(const char *a, const char *b);
Cliente *fila_buscar_por_nome(const Fila *f, const char *nome);
int      fila_quantos_a_frente(const Fila *f, const Cliente *alvo);
int      fila_eh_heap_valido(const Fila *f);

#endif
