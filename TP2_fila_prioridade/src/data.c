#include "data.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static int eh_bissexto(int ano)
{
    return (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
}

static int dias_no_mes(int ano, int mes)
{
    static const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (mes == 2 && eh_bissexto(ano)) {
        return 29;
    }
    return dias[mes - 1];
}

int parse_data(const char *s, Data *d)
{
    int i;

    if (strlen(s) != 10) {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (s[i] != '-') {
                return 0;
            }
        } else if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    d->ano = (s[0] - '0') * 1000 + (s[1] - '0') * 100 + (s[2] - '0') * 10 + (s[3] - '0');
    d->mes = (s[5] - '0') * 10 + (s[6] - '0');
    d->dia = (s[8] - '0') * 10 + (s[9] - '0');

    if (d->ano < ANO_MINIMO) {
        return 0;
    }
    if (d->mes < 1 || d->mes > 12) {
        return 0;
    }
    if (d->dia < 1 || d->dia > dias_no_mes(d->ano, d->mes)) {
        return 0;
    }
    return 1;
}

void data_para_texto(const Data *d, char *buf, size_t tam)
{
    snprintf(buf, tam, "%04d-%02d-%02d", d->ano, d->mes, d->dia);
}

int comparar_datas(const Data *a, const Data *b)
{
    if (a->ano != b->ano) {
        return a->ano - b->ano;
    }
    if (a->mes != b->mes) {
        return a->mes - b->mes;
    }
    return a->dia - b->dia;
}

Data data_do_sistema(void)
{
    time_t agora = time(NULL);
    struct tm *lt = localtime(&agora);
    Data d;

    d.ano = lt->tm_year + 1900;
    d.mes = lt->tm_mon + 1;
    d.dia = lt->tm_mday;
    return d;
}

int calcular_idade(const Data *nasc, const Data *hoje)
{
    int idade = hoje->ano - nasc->ano;

    if (hoje->mes < nasc->mes || (hoje->mes == nasc->mes && hoje->dia < nasc->dia)) {
        idade--;
    }
    return idade;
}

int calcular_prioridade_idade(int idade)
{
    return (idade >= IDADE_PRIORITARIA) ? idade : PRIORIDADE_BASE;
}
