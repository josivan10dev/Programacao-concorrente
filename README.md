# Programacao-concorrente
Trabalho da disciplina de Sistemas Operacinais - UFC-QXD

Este projeto implementa a clássica solução do problema de produtor/consumidor em C, utilizando threads (`pthread`) e sincronização por mutex.

## Objetivo

Simular um buffer circular compartilhado entre produtores e consumidores, garantindo que:

- um produtor só insere dados quando há espaço no buffer;
- um consumidor só remove dados quando há itens disponíveis;
- o acesso ao buffer seja protegido por exclusão mútua.

## Estrutura do código

O arquivo principal é:

- `trabalho.c`

### Componentes principais

- `Buffercircular`: representa o buffer circular.
  - `data[BUFF_SIZE]`: armazenamento dos itens;
  - `in`: índice de inserção;
  - `out`: índice de remoção;
  - `count`: quantidade atual de itens no buffer;
  - `lock`: mutex usado para proteger o acesso ao buffer.

- `ThreadArgs`: estrutura usada para passar argumentos para cada thread.
  - `id`: identificador da thread;
  - `buffer`: ponteiro para o buffer compartilhado;
  - `items_do_process`: quantidade de itens a serem produzidos/consumidos por aquela thread.

## Funcionalidades implementadas

### Produção
A rotina `rotina_produtor` gera itens de forma sequencial e tenta inseri-los no buffer.

Se o buffer estiver cheio, a thread aguarda em loop até que haja espaço:

```c
while (!buffer_insert(b, item))
{
    usleep(10000);
}
```

### Consumo
A rotina `rotina_consumidor` remove itens do buffer.

Se o buffer estiver vazio, a thread fica esperando até que algum item seja produzido:

```c
while (!buffer_remove(b, &item))
{
    usleep(10000);
}
```

### Sincronização
O acesso ao buffer é protegido por mutex:

```c
pthread_mutex_lock(&(b->lock));
...
pthread_mutex_unlock(&(b->lock));
```

Isso evita condições de corrida e inconsistências no controle do buffer.

## Constantes do projeto

```c
#define BUFF_SIZE 10
#define NUM_ITEMS 50
```

- `BUFF_SIZE`: capacidade máxima do buffer circular.
- `NUM_ITEMS`: quantidade de itens produzidos por cada produtor.

## Como compilar

No terminal, execute:

```bash
gcc trabalho.c -pthread -o trabalho
```

## Como executar

```bash
./trabalho
```

Ou no Windows, usando o terminal do PowerShell:

```powershell
./trabalhoSO.exe
```

## Observações sobre o funcionamento

- O programa cria 2 produtores e 2 consumidores.
- Cada produtor gera 50 itens.
- O total de itens produzidos é 100.
- O buffer tem capacidade de 10 itens.
- A lógica usa espera ativa (`busy waiting`) enquanto o buffer está cheio ou vazio.

## Exemplo de saída esperada

```text
Iniciando 2 Produtores e 2 Consumidores...
produtor 1 produziu: 1
consumidor 1 consumiu: 1
produtor 2 produziu: 1001
...
Todos os itens foram produzidos e consumidos com sucesso!
```

## Conclusão

Este trabalho demonstra de forma prática o uso de threads em C para resolver o problema clássico de sincronização entre produtores e consumidores, reforçando conceitos como exclusão mútua, controle de acesso compartilhado e concorrência.
