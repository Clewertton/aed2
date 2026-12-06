/* Datas, idade e prioridade por idade. */
#ifndef DATA_H
#define DATA_H

#include <stddef.h>

#define IDADE_PRIORITARIA 60
#define PRIORIDADE_BASE   59
#define ANO_MINIMO        1900

typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

/* Converte "AAAA-MM-DD" em Data. Retorna 1 se o formato e a data forem validos. */
int  parse_data(const char *s, Data *d);
void data_para_texto(const Data *d, char *buf, size_t tam);
/* Negativo se a < b, zero se iguais, positivo se a > b. */
int  comparar_datas(const Data *a, const Data *b);
Data data_do_sistema(void);
/* Idade em anos completos na data "hoje". */
int  calcular_idade(const Data *nasc, const Data *hoje);
/* 0 a 59 anos vale 59; a partir de 60 vale a propria idade. */
int  calcular_prioridade_idade(int idade);

#endif
