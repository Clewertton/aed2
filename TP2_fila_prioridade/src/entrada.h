/* Leitura de texto e da data atual. */
#ifndef ENTRADA_H
#define ENTRADA_H

#include <stddef.h>
#include "data.h"

#define MAX_LINHA 256

/* Se ligado, repete na tela cada linha lida (opcao --eco). */
void entrada_definir_eco(int ligado);
/* Le uma linha inteira (aceita espacos), sem o '\n'. Retorna 0 no fim da entrada. */
int  ler_linha(const char *prompt, char *buf, size_t tam);
/* Remove espacos do inicio e do fim. */
void aparar(char *s);
/* Reduz sequencias de espacos no meio do texto a um unico espaco. */
void compactar_espacos(char *s);
/* Pede a data atual; Enter usa a data do sistema. */
Data ler_data_atual(void);

#endif
