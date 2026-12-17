#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFF_SIZE 10
#define NUM_ITEMS 50

// estrutura do buffer
typedef struct
{
    int data[BUFF_SIZE];
    int in;
    int out;
    int count;
    pthread_mutex_t lock;

} Buffercircular;

// estrutura para passar os argumentos
typedef struct
{
    int id;
    Buffercircular *buffer;
    int items_do_process;
} ThreadArgs;

// funções pra manipular o buffer
int buffer_insert(Buffercircular *b, int item)
{
    pthread_mutex_lock(&(b->lock));

    if (b->count == BUFF_SIZE)
    {
        pthread_mutex_unlock(&(b->lock));
        return 0;
    }

    b->data[b->in] = item;
    b->in = (b->in + 1) % BUFF_SIZE;
    b->count++;

    pthread_mutex_unlock(&(b->lock));
    return 1;
}

int buffer_remove(Buffercircular *b, int *item)
{
    pthread_mutex_lock(&(b->lock));
    if (b->count == 0)
    {
        pthread_mutex_unlock(&(b->lock));
        return 0;
    }

    *item = b->data[b->out];
    b->out = (b->out + 1) % BUFF_SIZE;
    b->count--;

    pthread_mutex_unlock(&(b->lock));
    return 1;
}

// funções para a ação de produtores e consumidores
void *rotina_produtor(void *arg)
{
    ThreadArgs *args = (ThreadArgs *)arg;
    int id = args->id;
    Buffercircular *b = args->buffer;
    int total = args->items_do_process;

    for (int i = 1; i <= total; i++)
    {
        int item = (id * 1000) + i; //associando cada item criado ao seu produtor

        while (!buffer_insert(b, item))
        {
            usleep(10000);
        }

        printf("produtor %d produziu: %d\n", id, item);
        usleep(5000);
    }
    return NULL;
}

void *rotina_consumidor(void *arg)
{
    ThreadArgs *args = (ThreadArgs *)arg;
    int id = args->id;
    Buffercircular *b = args->buffer;
    int total = args->items_do_process;

    for (int i = 1; i <= total; i++)
    {
        int item;

        while (!buffer_remove(b, &item))
        {
            usleep(10000);
        }
        printf("consumidor %d consumiu: %d\n", id, item);
    }
    return NULL;
}

int main()
{

    int m = 2;
    int n = 2;

    int total_prod = m * NUM_ITEMS;
    int itens_por_consu = total_prod / n;

    Buffercircular buffer;
    buffer.in = 0;
    buffer.out = 0;
    buffer.count = 0;
    pthread_mutex_init(&(buffer.lock), NULL);

    pthread_t prod_threads[m];
    pthread_t cons_threads[n];

    ThreadArgs prod_args[m];
    ThreadArgs cons_args[n];

    printf("Iniciando %d Produtores e %d Consumidores...\n", m, n);

    for (int i = 0; i < m; i++)
    {
        prod_args[i].id = i + 1;
        prod_args[i].buffer = &buffer;
        prod_args[i].items_do_process = NUM_ITEMS;
        pthread_create(&prod_threads[i], NULL, rotina_produtor, &prod_args[i]);
    }

    for (int i = 0; i < n; i++)
    {
        cons_args[i].id = i + 1;
        cons_args[i].buffer = &buffer;
        cons_args[i].items_do_process = itens_por_consu;
        pthread_create(&cons_threads[i], NULL, rotina_consumidor, &cons_args[i]);
    }

    for (int i = 0; i < m; i++)
    {
        pthread_join(prod_threads[i], NULL);
    }
    for (int i = 0; i < n; i++)
    {
        pthread_join(cons_threads[i], NULL);
    }

    pthread_mutex_destroy(&(buffer.lock));
    printf("Todos os itens foram produzidos e consumidos com sucesso!\n");

    return 0;
} 