# Algoritmos e Estruturas de Dados II

![C](https://img.shields.io/badge/C-A8B9CC?style=flat-square&logo=c&logoColor=black)
![UEA](https://img.shields.io/badge/UEA-EST-006633?style=flat-square)

Repositório com os trabalhos práticos e exercícios da disciplina de **Algoritmos e Estruturas de Dados II** do curso de **Sistemas de Informação** da **Universidade do Estado do Amazonas (UEA – EST)**, todos implementados em **C**.

> 🇺🇸 Coursework for *Algorithms and Data Structures II* (Information Systems, UEA): sorting algorithm benchmarks, a max-heap priority queue with automated tests, and course exercises, all written in C.

## 📂 Conteúdo

| Pasta | O que tem |
|---|---|
| [`TP2_fila_prioridade`](./TP2_fila_prioridade) | **Fila de prioridades com heap de máxima**: fila virtual de restaurante com prioridade por idade e desempate por ordem de chegada. Código modular (`src/`), `Makefile` e **44 testes automáticos**. |
| [`TP1_atv_empirica`](./TP1_atv_empirica) | **Avaliação empírica de algoritmos de ordenação**: comparação de desempenho com resultados em CSV e relatório em PDF. |
| [`aed2`](./aed2) | Exercícios de aula de AED II. |
| [`aed1`](./aed1) | Primeiro trabalho da disciplina. |

## ⭐ Destaque: TP2 – Fila de Prioridades

- Heap de máxima com chave composta `(prioridadeIdade, -ordemChegada)`
- Separação em módulos (`data`, `fila`, `entrada`, `main`) com responsabilidades bem definidas
- Leitura segura de entrada com `fgets`
- Suíte de testes própria executada com `make teste`

```bash
cd TP2_fila_prioridade
make          # compila
./fila        # executa no modo interativo
make teste    # roda os testes automáticos
```

Mais detalhes no [README do TP2](./TP2_fila_prioridade).

## 🛠️ Como compilar os demais programas

É necessário um compilador C, como o GCC:

```bash
gcc -std=c99 -Wall -Wextra -O2 arquivo.c -o programa
./programa
```

## 👨‍💻 Autor

**Clewerton Souza** — Estudante de Sistemas de Informação (UEA)
[LinkedIn](https://www.linkedin.com/in/clewerton-souza-288543295) · [GitHub](https://github.com/Clewertton)
