#include <stdio.h>
#include <stdlib.h>
#include "fprio.h"

// Cria uma fila vazia.
// Retorno: ponteiro para a fila criada ou NULL se erro.
struct fprio_t *fprio_cria ()
{
  struct fprio_t *f = malloc(sizeof(struct fprio_t));
  if(!f)
     return NULL;

  f->num = 0;
  f->prim = NULL;
  f->fim = NULL;

  return f;
}

// Libera todas as estruturas de dados da fila, inclusive os itens.
// Retorno: NULL.
struct fprio_t *fprio_destroi (struct fprio_t *f)
{
  if(f == NULL)
   return NULL; 

  struct fpnodo_t *n = f->prim; // ponteiro para percorrer
  struct fpnodo_t *aux; // ponteiro auxiliar para liberar memória

  while(n != NULL) // percorre a fila liberarndo memória
  {
    aux = n->prox;
    free(n->item);
    free(n);
    n = aux;
  }
  free(f); // libera a fila
  return NULL;
}

// Insere o item na fila, mantendo-a ordenada por prioridades crescentes.
// Itens com a mesma prioridade devem respeitar a politica FIFO (retirar
// na ordem em que inseriu).
// Inserir duas vezes o mesmo item (o mesmo ponteiro) é um erro.
// Retorno: número de itens na fila após a operação ou -1 se erro.
int fprio_insere (struct fprio_t *f, void *item, int tipo, int prio)
{
  if(!f || !item)
   return -1;

  struct fpnodo_t *aux = f->prim; // nodo auxiliar para percorrer

  while(aux != NULL) // confere se o item já está na lista 
  {
    if(aux->item == item) 
      return -1;
    aux = aux->prox;
  }

  struct fpnodo_t *n = malloc(sizeof(struct fpnodo_t)); // nodo a ser inserido
  if(!n)
    return -1;
  n->item = item;
  n->tipo = tipo;
  n->prio = prio;
  n->prox = NULL;
  
  if(f->prim == NULL)
  {
    f->prim = n;
    f->fim = n;

    (f->num)++;
    return f->num;
  }

  struct fpnodo_t *ant = NULL; // anterior ao auxiliar;

  for(aux = f->prim; aux != NULL && aux->prio <= prio; aux = aux->prox)
    ant = aux; // percorre a fila com aux e ant até a posição adequada
  
  if(ant == NULL) // caso n seja a nova cabeça 
  {
    n->prox = f->prim;
    f->prim = n;
    (f->num)++;
    return f->num;
  }
  
  n->prox = aux; // encaixa n entre aux e ant
  ant->prox = n;

  if(aux == NULL)
    f->fim = n;
  
  (f->num)++;
  return f->num;
}

// Retira o primeiro item da fila e o devolve; o tipo e a prioridade
// do item são devolvidos nos parâmetros "tipo" e "prio".
// Retorno: ponteiro para o item retirado ou NULL se fila vazia ou erro.
void *fprio_retira (struct fprio_t *f, int *tipo, int *prio)
{
  if(f == NULL || f->prim == NULL || tipo == NULL || prio == NULL || f->num == 0)
   return NULL;

  struct fpnodo_t *aux = f->prim;
  
  if(prio)
    *prio = aux->prio;
  if(tipo)
    *tipo = aux->tipo;

  f->prim = aux->prox;
  void *i = aux->item;

  free(aux);

  (f->num)--;

  return i;
}

// Informa o número de itens na fila.
// Retorno: N >= 0 ou -1 se erro.
int fprio_tamanho (struct fprio_t *f)
{
  if(f == NULL)
   return -1;
   
  return f->num;
}

// Imprime o conteúdo da fila no formato "(tipo prio) (tipo prio) ..."
// Para cada item deve ser impresso seu tipo e sua prioridade, com um
// espaço entre valores, sem espaços antes ou depois e sem nova linha.
void fprio_imprime (struct fprio_t *f)
{
  if(f == NULL || f->num == 0)
   return;
  
  struct fpnodo_t *n;

  for(n = f->prim; n != f->fim; n = n->prox)
    printf("%d %d ", n->tipo, n->prio);

  printf("%d %d", n->tipo, n->prio);

}
