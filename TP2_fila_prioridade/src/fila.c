#include "fila.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Cliente *criar_cliente(const char *nome, const Data *nasc, const Data *hoje)
{
    Cliente *c = (Cliente *)malloc(sizeof(Cliente));

    if (c == NULL) {
        return NULL;
    }
    snprintf(c->nome, MAX_NOME, "%s", nome);
    c->nascimento = *nasc;
    c->idade = calcular_idade(nasc, hoje);
    c->prioridadeIdade = calcular_prioridade_idade(c->idade);
    c->ordemChegada = 0;  /* atribuida em fila_inserir */
    return c;
}

/* Compara (prioridadeIdade, -ordemChegada): chegar antes vence o empate. */
int comparar_chaves(const Cliente *a, const Cliente *b)
{
    long segA, segB;

    if (a->prioridadeIdade != b->prioridadeIdade) {
        return (a->prioridadeIdade > b->prioridadeIdade) ? 1 : -1;
    }
    segA = -a->ordemChegada;
    segB = -b->ordemChegada;
    if (segA != segB) {
        return (segA > segB) ? 1 : -1;
    }
    return 0;
}

static void trocar(Cliente **a, Cliente **b)
{
    Cliente *tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Desce A[i] ate restabelecer o heap de maxima. O(log n). */
static void heapfy(Cliente **A, int tam_heap, int i)
{
    int l = LEFT(i);
    int r = RIGHT(i);
    int m = i;

    if (l <= tam_heap && comparar_chaves(A[l], A[i]) > 0) {
        m = l;
    }
    if (r <= tam_heap && comparar_chaves(A[r], A[m]) > 0) {
        m = r;
    }
    if (m != i) {
        trocar(&A[i], &A[m]);
        heapfy(A, tam_heap, m);
    }
}

/* Sobe A[i] enquanto tiver mais prioridade que o pai. O(log n). */
static void subir(Cliente **A, int i)
{
    while (i > 1 && comparar_chaves(A[i], A[PARENT(i)]) > 0) {
        trocar(&A[i], &A[PARENT(i)]);
        i = PARENT(i);
    }
}

/* Remove e devolve a raiz; NULL se o heap estiver vazio. O(log n). */
static Cliente *heap_extrair_max(Cliente **A, int *tam_heap)
{
    Cliente *max;

    if (*tam_heap < 1) {
        return NULL;
    }
    max = A[1];
    A[1] = A[*tam_heap];
    (*tam_heap)--;
    heapfy(A, *tam_heap, 1);
    return max;
}

int fila_iniciar(Fila *f)
{
    f->A = (Cliente **)malloc((CAPACIDADE_INICIAL + 1) * sizeof(Cliente *));
    if (f->A == NULL) {
        return 0;
    }
    f->A[0] = NULL;  /* posicao 0 nao e usada */
    f->tam_heap = 0;
    f->capacidade = CAPACIDADE_INICIAL;
    f->proximaChegada = 0;
    return 1;
}

/* Define a ordem de chegada, insere no fim e sobe. O(log n) amortizado. */
int fila_inserir(Fila *f, Cliente *c)
{
    if (f->tam_heap == f->capacidade) {
        int nova = f->capacidade * 2;
        Cliente **tmp = (Cliente **)realloc(f->A, (nova + 1) * sizeof(Cliente *));

        if (tmp == NULL) {
            return 0;
        }
        f->A = tmp;
        f->capacidade = nova;
    }
    c->ordemChegada = f->proximaChegada++;
    f->tam_heap++;
    f->A[f->tam_heap] = c;
    subir(f->A, f->tam_heap);
    return 1;
}

Cliente *fila_remover(Fila *f)
{
    return heap_extrair_max(f->A, &f->tam_heap);
}

void fila_liberar(Fila *f)
{
    int i;

    for (i = 1; i <= f->tam_heap; i++) {
        free(f->A[i]);
    }
    free(f->A);
    f->A = NULL;
    f->tam_heap = 0;
    f->capacidade = 0;
}

/* Aplica extractMax numa copia do vetor de ponteiros. O(n log n). */
int fila_obter_ordem(const Fila *f, Cliente **saida)
{
    int n = f->tam_heap;
    int tam = n;
    int k = 0;
    Cliente **copia;

    if (n == 0) {
        return 1;
    }
    copia = (Cliente **)malloc((n + 1) * sizeof(Cliente *));
    if (copia == NULL) {
        return 0;
    }
    memcpy(copia, f->A, (n + 1) * sizeof(Cliente *));
    while (tam >= 1) {
        saida[k++] = heap_extrair_max(copia, &tam);
    }
    free(copia);
    return 1;
}

/* Compara nomes sem diferenciar maiusculas de minusculas. */
int nomes_iguais(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}

/* Entre homonimos, devolve o que esta mais a frente na fila. O(n). */
Cliente *fila_buscar_por_nome(const Fila *f, const char *nome)
{
    Cliente *alvo = NULL;
    int i;

    for (i = 1; i <= f->tam_heap; i++) {
        if (nomes_iguais(f->A[i]->nome, nome)) {
            if (alvo == NULL || comparar_chaves(f->A[i], alvo) > 0) {
                alvo = f->A[i];
            }
        }
    }
    return alvo;
}

/* Conta quem tem chave maior que a do alvo. O(n). */
int fila_quantos_a_frente(const Fila *f, const Cliente *alvo)
{
    int cont = 0;
    int i;

    for (i = 1; i <= f->tam_heap; i++) {
        if (comparar_chaves(f->A[i], alvo) > 0) {
            cont++;
        }
    }
    return cont;
}

/* Verifica A[PARENT(i)] >= A[i] para todo i >= 2. */
int fila_eh_heap_valido(const Fila *f)
{
    int i;

    for (i = 2; i <= f->tam_heap; i++) {
        if (comparar_chaves(f->A[PARENT(i)], f->A[i]) < 0) {
            return 0;
        }
    }
    return 1;
}
