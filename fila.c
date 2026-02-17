#include "fila.h"
#include <stdio.h>
#include <stdlib.h>

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fila_t *fila_cria ()
{
  struct fila_t *f;
  if(!(f = malloc(sizeof(struct fila_t))))
    return NULL;
  f->prim = NULL;
  f->ult = NULL;
  f->num = 0;
  return f;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fila_t *fila_destroi (struct fila_t *f)
{
  if(f == NULL)
    return NULL;

  struct fila_nodo_t *n = f->prim;
  struct fila_nodo_t *aux; 
  while(n != NULL)
  {
    aux = n->prox;
    free(n);
    n = aux;
  }
  free(f);
  return NULL;
}

// Insere um item no final da fila (politica FIFO).
// Retorno: 1 se tiver sucesso ou 0 se falhar.
int fila_insere (struct fila_t *f, int item)
{
  if (f == NULL)
    return 0;
  
  struct fila_nodo_t *n = malloc(sizeof(struct fila_nodo_t));
  if (!n) 
    return 0;

  n->item = item;
  n->prox = NULL;
  
  if(f->prim == NULL)
  {
    f->prim = n;
    f->ult = n;

    (f->num)++;
    return 1;
  }

  (f->ult)->prox = n;
  f->ult = n;
  
  (f->num)++;
  return 1;
}

// Retira o primeiro item da fila e o devolve
// Retorno 1 se a operação foi bem sucedida e 0 caso contrário
int fila_retira (struct fila_t *f, int *item)
{
  if(f == NULL || f->num == 0) 
    return 0;
  
  struct fila_nodo_t *n = f->prim;

  f->prim = n->prox;
  (f->num)--;
  *item = n->item;
  free(n);

  return 1;    
}

// Imprime o conteúdo da fila 
void fila_imprime (struct fila_t *f)
{
  if(f == NULL || f->num == 0)
    return;

  struct fila_nodo_t *n = f->prim;
  
  while(n != f->ult)
  {
    printf("%d ", n->item);
    n = n->prox;
  }
  printf("%d", n->item);

  return;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro
int fila_tamanho (struct fila_t *f)
{
  if (f == NULL)
    return -1;
  return f->num;
}
