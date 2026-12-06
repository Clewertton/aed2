# TP2 – Fila de Prioridades com Heap de Máxima

**Universidade do Estado do Amazonas (UEA) · Escola Superior de Tecnologia (EST)**
**Disciplina:** Algoritmos e Estruturas de Dados II
**Professor:** Márcio Palheta Piedade, D.Sc.

Fila virtual de um restaurante do Rio de Janeiro, implementada com **heap de máxima** em C (dividido em módulos dentro de `src/`). A prioridade para sentar é definida pela idade, e os empates são resolvidos pela ordem de chegada.

## Regras de prioridade

| Idade | `prioridadeIdade` |
|---|---|
| 0 a 59 anos | 59 (todos equivalentes) |
| 60 anos ou mais | a própria idade (quanto mais velho, maior a prioridade) |

Em empate de `prioridadeIdade`, vence quem chegou antes (`ordemChegada` menor).

A chave do heap é composta e comparada lexicograficamente: **(`prioridadeIdade`, `-ordemChegada`)**. O sinal invertido no segundo componente faz quem chegou antes "subir" no heap de máxima. A idade é calculada em **anos completos** (o aniversário precisa já ter ocorrido no ano da data atual).

## Estrutura do repositório

```
tp2-fila-prioridade/
|-- Makefile                  # make / make teste / make clean
|-- README.md                 # este arquivo
|-- .gitignore                # ignora executáveis e arquivos temporários
|-- src/
|   |-- data.h / data.c       # datas: validação AAAA-MM-DD, idade em anos completos, prioridade por idade
|   |-- fila.h / fila.c       # Cliente, chave composta, heap de máxima (HEAPFY, subir, extractMax) e TAD Fila
|   |-- entrada.h / entrada.c # leitura de linhas (nomes com espaços) e da data atual
|   `-- main.c                # menu e ações da atendente
|-- tests/
|   |-- testes.c              # 44 testes automáticos
|   `-- testes.h
`-- exemplos/
    `-- entrada_pdf.txt       # entrada que reproduz o exemplo de execução do enunciado
```

| Módulo | Responsabilidade |
|---|---|
| `data` | Não conhece fila nem cliente: só datas, idade e a regra 0-59 → 59, ≥ 60 → idade. |
| `fila` | Estruturas `Cliente` e `Fila`, comparação da chave composta e todo o heap. Usa `data`. |
| `entrada` | Leitura segura de texto (`fgets`), limpeza de espaços e pedido da data atual. |
| `main` | Menu e ações (incluir, chamar, listar, consultar). Só usa as funções públicas dos outros módulos. |

## Como compilar

É necessário um compilador C (por exemplo, o GCC) e, de preferência, o `make`.

```bash
make                # gera o executável ./fila
```

Sem o `make`:

```bash
gcc -std=c99 -Wall -Wextra -O2 src/data.c src/fila.c src/entrada.c tests/testes.c src/main.c -o fila
```

## Como executar

```bash
./fila              # modo interativo (Linux/macOS)
fila.exe            # modo interativo (Windows)
./fila --eco < exemplos/entrada_pdf.txt   # reproduz o exemplo do enunciado (Linux/macOS)
./fila --teste      # roda os testes automáticos (PASS/FAIL)
make teste          # compila e roda os testes (equivale ao comando acima)
```

No PowerShell (Windows), o operador `<` não funciona; use:

```powershell
Get-Content exemplos\entrada_pdf.txt | .\fila.exe --eco
.\fila.exe --teste
```

O parâmetro `--eco` apenas repete na tela cada linha lida da entrada, para que a execução com arquivo apareça como uma conversa (igual ao exemplo do enunciado).

> O programa exibe apenas caracteres ASCII, sem acentos, para funcionar em qualquer terminal (inclusive o do Windows).

## Formato de entrada

- **Data atual:** ao iniciar, o programa pede a data atual **uma única vez**, no formato `AAAA-MM-DD`. Pressionar **Enter** usa a data do sistema. Isso padroniza a correção (por exemplo, `2025-10-28`).
- **Nome:** texto livre, com espaços (ex.: `Maria Silva`). Espaços extras no início, no fim e repetidos no meio são removidos. Máximo de 99 caracteres.
- **Data de nascimento:** `AAAA-MM-DD`, com data existente (considera anos bissextos), ano maior ou igual a 1900 e não posterior à data atual. Qualquer outro formato é rejeitado com mensagem de erro.
- **Menu:** número da opção.

```
1) Incluir cliente
2) Chamar proximo
3) Listar fila por prioridade
4) Quantos estao a frente de <nome>
0) Sair
```

## Exemplo de execução

```
> 1
Nome: Maria Silva
Nascimento (AAAA-MM-DD): 1950-03-12
[OK] Maria Silva (75 anos) incluido(a) com prioridadeIdade=75

> 1
Nome: Joao Souza
Nascimento (AAAA-MM-DD): 1992-07-01
[OK] Joao Souza (33 anos) incluido(a) com prioridadeIdade=59

> 3
1) Maria Silva | nasc. 1950-03-12 | 75 anos | prio 75
2) Joao Souza | nasc. 1992-07-01 | 33 anos | prio 59

> 4
Nome: Joao Souza
Pessoas a frente: 1

> 2
Chamado: Maria Silva, 75 (prio 75)
  posicao anterior: 1o da fila (indice 1 do heap) | chegada n. 1
```

## Operações e complexidade

| Operação | Como é feita | Custo |
|---|---|---|
| Incluir | coloca no fim do vetor e **sobe** (`subir`) enquanto tiver mais prioridade que o pai | O(log n) amortizado |
| Chamar próximo | `extractMax`: troca a raiz pelo último elemento e aplica `HEAPFY` | O(log n) |
| Listar | copia o vetor de ponteiros e aplica `extractMax` na **cópia** (a fila original não é alterada) | O(n log n) |
| Quantos à frente | varredura do vetor: acha o cliente pelo nome e conta quem tem chave maior | O(n) |
| Sair | libera cada cliente e o vetor do heap | O(n) |

Nenhuma operação reordena a fila inteira para funcionar: inserção e remoção usam apenas `subir` e `HEAPFY`.

## Decisões de projeto

- **Divisão em módulos** (`data`, `fila`, `entrada`, `main`) com `.h`/`.c`: o `main.c` só cuida da interação, e os testes ficam separados em `tests/` e rodam com `./fila --teste`.
- **Heap como vetor indexado a partir de 1**, com `PARENT(i) = i/2`, `LEFT(i) = 2i`, `RIGHT(i) = 2i + 1` e `tam_heap`, seguindo o padrão visto em aula. O `HEAPFY` é recursivo, como no pseudocódigo dos slides.
- **O heap guarda ponteiros** (`Cliente *`). Assim as trocas são baratas e a listagem pode copiar só os ponteiros, sem duplicar os clientes.
- **Vetor dinâmico:** começa com 16 posições e dobra de tamanho quando enche (`realloc`). Por causa disso, a inserção é O(log n) **amortizado** (o crescimento do vetor acontece raramente).
- **Estabilidade:** garantida pela chave composta (`prioridadeIdade`, `-ordemChegada`). A `ordemChegada` é um contador que só cresce e é atribuído na inclusão.
- **Nomes repetidos:** a consulta usa o **primeiro da fila**, isto é, entre os homônimos, o que está mais à frente (maior prioridade).
- **Comparação de nomes:** ignora maiúsculas e minúsculas (letras ASCII). Acentos precisam coincidir.
- **"Posição anterior" ao chamar:** como a remoção é sempre do topo, o programa informa que a posição anterior era o 1º lugar da fila (índice 1 do heap) e a ordem de chegada do cliente.
- **Data atual:** informada uma vez no início (ou data do sistema com Enter), conforme a observação do enunciado. A idade de cada cliente é calculada na inclusão.
- **Leitura de linhas** com `fgets`, que aceita nomes com espaços e evita estouro de buffer. Fim da entrada (EOF) é tratado como "Sair", com liberação de memória.
- **Memória:** todo cliente alocado é liberado ao ser chamado ou ao sair do programa. O código foi verificado com AddressSanitizer, sem vazamentos.

## Testes

`./fila --teste` executa 44 verificações automáticas (`tests/testes.c`), com data atual fixa em `2025-10-28`:

- validação de datas (bissexto, mês/dia inexistentes, formato errado, ano mínimo);
- cálculo de idade em anos completos (aniversário hoje, amanhã e 29/02);
- regra de prioridade (59 contra 60 anos) e ordem de saída;
- estabilidade por ordem de chegada (60 clientes misturando idosos e não idosos);
- listagem sem destruir a fila (tamanho e vetor do heap inalterados);
- consulta "quantos à frente", incluindo nomes repetidos e nome inexistente;
- teste aleatório com 2000 inserções e remoções, conferindo a propriedade do heap a cada passo