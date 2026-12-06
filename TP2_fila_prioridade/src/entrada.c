#include "entrada.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int eco_entrada = 0;

void entrada_definir_eco(int ligado)
{
    eco_entrada = ligado;
}

void aparar(char *s)
{
    size_t ini = 0;
    size_t fim = strlen(s);

    while (fim > 0 && isspace((unsigned char)s[fim - 1])) {
        s[--fim] = '\0';
    }
    while (s[ini] != '\0' && isspace((unsigned char)s[ini])) {
        ini++;
    }
    if (ini > 0) {
        memmove(s, s + ini, strlen(s + ini) + 1);
    }
}

void compactar_espacos(char *s)
{
    char *dst = s;
    int ultimo_foi_espaco = 0;

    for (; *s != '\0'; s++) {
        if (isspace((unsigned char)*s)) {
            if (!ultimo_foi_espaco) {
                *dst++ = ' ';
            }
            ultimo_foi_espaco = 1;
        } else {
            *dst++ = *s;
            ultimo_foi_espaco = 0;
        }
    }
    *dst = '\0';
}

int ler_linha(const char *prompt, char *buf, size_t tam)
{
    size_t n;
    int c;

    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }
    if (fgets(buf, (int)tam, stdin) == NULL) {
        return 0;
    }
    n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[--n] = '\0';
        if (n > 0 && buf[n - 1] == '\r') {
            buf[--n] = '\0';
        }
    } else {
        /* linha maior que o buffer: descarta o resto */
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    if (eco_entrada) {
        printf("%s\n", buf);
    }
    return 1;
}

Data ler_data_atual(void)
{
    char linha[MAX_LINHA];
    Data d;

    for (;;) {
        if (!ler_linha("Data atual (AAAA-MM-DD) [Enter = data do sistema]: ", linha, sizeof linha)) {
            return data_do_sistema();
        }
        aparar(linha);
        if (linha[0] == '\0') {
            return data_do_sistema();
        }
        if (parse_data(linha, &d)) {
            return d;
        }
        printf("[ERRO] Data invalida. Use AAAA-MM-DD com uma data existente.\n");
    }
}
