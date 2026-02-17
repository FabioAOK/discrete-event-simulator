// programa principal do projeto "The Boys - 2024/2"
// Autor: Fabio Aleixo de Oliveira Karvat, GRR 20254246

// seus #includes vão aqui
#include <stdio.h>
#include <stdlib.h>
#include "fila.h"
#include "fprio.h"
#include "conjunto.h"
#include <math.h>
#include <time.h>

// seus #defines vão aqui

#define T_INICIO 0
#define T_FIM_DO_MUNDO 525600
#define N_TAMANHO_MUNDO 20000
#define N_HABILIDADES 10
#define N_HEROIS (N_HABILIDADES * 5)
#define N_BASES (N_HEROIS / 5)
#define N_MISSOES (T_FIM_DO_MUNDO / 100)
#define N_COMPOSTOS_V (N_HABILIDADES * 3)
#define INT_MAX (N_TAMANHO_MUNDO * 3)

// minimize o uso de variáveis globais

//declarando entidades

struct local
{
  int x;
  int y;
};

struct base
{
  int id;
  int lot;
  struct cjto_t *hab;
  struct cjto_t *pres;
  struct fila_t *esp;
  struct local loc;
  int missoes;
  int esp_max;
};

struct heroi
{
  int id;
  struct cjto_t *hab;
  int pac;
  int vel;
  int exp;
  int base;
  int vivo;
};

struct missao
{
  int id;
  struct cjto_t *hab;
  struct local loc;
  int cumprida;
  int tentativas;
};

struct mundo
{
  int Nherois;
  struct heroi herois[N_HEROIS];
  int Nbases;
  struct base bases[N_BASES];
  int Nmissoes;
  struct missao missoes[N_MISSOES];
  int Nhabilidades;
  int Ncompostosv;
  int Tmundo;
  int relogio;
};

//struct para guardar os parametros dos eventos nos itens da lef 

struct evento
{
  int T;
  int H;
  int B;
  int D;
  int M;
};


//funções dos eventos:

int distancia(struct local A, struct local B)
{
  int dx = A.x - B.x;
  int dy = A.y - B.y;
  double d = sqrt((double)dx*dx + (double)dy*dy);
  return (int) ceil(d);

}

struct cjto_t *base_calc_hab(int B, struct base M_bases[], struct heroi M_herois[], struct cjto_t *ant)
{
  cjto_destroi(ant);
  
  struct cjto_t *C = cjto_cria(N_HABILIDADES);
  struct cjto_t *aux;
  
  for(int i = 0; i < N_HEROIS; i++)
    if(cjto_pertence(M_bases[B].pres, i))
    {
      aux = C;
      C = cjto_uniao(C, M_herois[i].hab);
      cjto_destroi(aux);
    }  

  return C;
}

void Chega(int T, int H, int B, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  int espera;
  
  M_herois[H].base = B; //atualiza base de H
  
  if(cjto_card(M_bases[B].pres) < M_bases[B].lot && fila_tamanho(M_bases[B].esp) == 0) //se há vagas em B e a fila de espera em B est´a vazia: espera = true
    espera = 1;
  else                                                         //senão: espera = (paciência de H) > (10 * tamanho da fila em B)
    espera = M_herois[H].pac > 10 * fila_tamanho(M_bases[B].esp);

  if(espera)            //se espera: cria e insere na LEF o evento ESPERA (agora, H, B)
  {
    struct evento *esp = malloc(sizeof(struct evento));
    esp->T = T;
    esp->H = H;
    esp->B = B;
    esp->D = -1;
    esp->M = -1;
    fprio_insere(lef, esp, 2, T);

    printf("%6d: CHEGA  HEROI %2d BASE %d (%2d/%2d) ESPERA\n", T, H, B, cjto_card(M_bases[B].pres), M_bases[B].lot);
  }
 
  else                  //senâo: cria e insere na LEF o evento DESISTE (agora, H, B)
  {
    struct evento *des = malloc(sizeof(struct evento));
    des->T = T;
    des->H = H;
    des->B = B;
    des->D = -1;
    des->M = -1;
    fprio_insere(lef, des, 3, T);

    printf("%6d: CHEGA  HEROI %2d BASE %d (%2d/%2d) DESISTE\n", T, H, B, cjto_card(M_bases[B].pres), M_bases[B].lot);
  }

}

void Espera(int T, int H, int B, struct fprio_t *lef, struct base M_bases[])
{
  fila_insere(M_bases[B].esp, H);  //adiciona H ao fim da fila de espera de B
  
  if(M_bases[B].esp_max < fila_tamanho(M_bases[B].esp))
    M_bases[B].esp_max = fila_tamanho(M_bases[B].esp);

  struct evento *av = malloc(sizeof(struct evento));  //cria e insere na LEF o evento AVISA (agora, B)
  av->T = T;
  av->B = B;
  av->H = -1;
  av->D = -1;
  av->M = -1;
  fprio_insere(lef, av, 4, T);

  printf("%6d: ESPERA HEROI %2d BASE %d (%2d)\n", T, H, B, fila_tamanho(M_bases[B].esp) - 1);
}

void Desiste(int T, int H, int B, struct fprio_t *lef)
{
  int dest = rand() % N_BASES;  //escolhe uma base destino D aleatória

  struct evento *viaj = malloc(sizeof(struct evento));   //cria e insere na LEF o evento VIAJA (agora, H, D)
  viaj->T = T;
  viaj->H = H;
  viaj->D = dest;
  viaj->B = B;
  viaj->M = -1;
  fprio_insere(lef, viaj, 7, T);

  printf("%6d: DESIST HEROI %2d BASE %d\n", T, H, B);
}

void Avisa(int T, int B, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  int her;
  
  printf("%6d: AVISA  PORTEIRO BASE %d (%2d/%2d) FILA [ ", T, B, cjto_card(M_bases[B].pres), M_bases[B].lot);
  fila_imprime(M_bases[B].esp);
  printf(" ]\n");

  while(cjto_card(M_bases[B].pres) < M_bases[B].lot && fila_tamanho(M_bases[B].esp) > 0) //enquanto houver vaga em B e houver heróis esperando na fila:
  {
    fila_retira(M_bases[B].esp, &her); //retira primeiro herói (H’) da fila de B

    cjto_insere(M_bases[B].pres, her);  //adiciona H’ ao conjunto de heróis presentes em B

    M_bases[B].hab = base_calc_hab(B, M_bases, M_herois, M_bases[B].hab);

    struct evento *entr = malloc(sizeof(struct evento));
    entr->T = T;
    entr->H = her;
    entr->B = B;
    entr->D = -1;
    entr->M = -1;
    fprio_insere(lef, entr, 5, T);

    printf("%6d: AVISA  PORTEIRO BASE %d ADMITE %2d\n", T, B, her);
  }
}

void Entra(int T, int H, int B, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  int TPB = 15 + M_herois[H].pac * (rand() % 20 + 1 );  //calcula TPB = tempo de permanência na base

  struct evento *sai = malloc(sizeof(struct evento)); //cria e insere na LEF o evento SAI (agora + TPB, H, B)
  sai->T = T + TPB;
  sai->H = H;
  sai->B = B;
  sai->D = -1;
  sai->M = -1;
  fprio_insere(lef, sai, 6, T + TPB);

  printf("%6d: ENTRA  HEROI %2d BASE %d (%2d/%2d) SAI %d\n", T, H, B, cjto_card(M_bases[B].pres), M_bases[B].lot, T + TPB);
}

void Sai(int T, int H, int B, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  cjto_retira(M_bases[B].pres, H);  //retira H do conjunto de heróis presentes em B
  M_bases[B].hab = base_calc_hab(B, M_bases, M_herois, M_bases[B].hab);

  int dest = rand() % N_BASES;  //escolhe uma base destino D aleatória

  struct evento *viaj = malloc(sizeof(struct evento));  //cria e insere na LEF o evento VIAJA (agora, H, D)
  viaj->T = T;
  viaj->H = H;
  viaj->D = dest;
  viaj->B = B;
  viaj->M = -1;
  fprio_insere(lef, viaj, 7, T);

  struct evento *av = malloc(sizeof(struct evento));  //cria e insere na LEF o evento AVISA (agora, B)
  av->T = T;
  av->B = B;
  av->H = -1;
  av->D = -1;
  av->M = -1;
  fprio_insere(lef, av, 4, T);

  printf("%6d: SAI    HEROI %2d BASE %d (%2d/%2d)\n", T, H, B, cjto_card(M_bases[B].pres), M_bases[B].lot);
}

void Viaja(int T, int H, int B, int D, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  int dist = distancia(M_bases[B].loc, M_bases[D].loc);  //calcula duração da viagem:

  int dur = dist / M_herois[H].vel;
  
  struct evento *cheg = malloc(sizeof(struct evento));  //cria e insere na LEF o evento CHEGA (agora + duração, H, D)
  cheg->T = T + dur;
  cheg->H = H;
  cheg->B = D;
  cheg->D = -1;
  cheg->M = -1;
  fprio_insere(lef, cheg, 1, T + dur);

  printf("%6d: VIAJA  HEROI %2d BASE %d BASE %d DIST %5d VEL %3d CHEGA %d\n", T, H, B, D, dist, M_herois[H].vel, T + dur);
}

void Morre(int T, int H, int B, int M, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[])
{
  cjto_retira(M_bases[B].pres, H); //retira H do conjunto de heróis presentes em B
  M_bases[B].hab = base_calc_hab(B, M_bases, M_herois, M_bases[B].hab);

  M_herois[H].vivo = 0;  //muda o status de H para morto

  struct evento *av = malloc(sizeof(struct evento)); //cria e insere na LEF o evento AVISA (agora, B)
  av->T = T;
  av->B = B;
  av->H = -1;
  av->D = -1;
  av->M = -1;
  fprio_insere(lef, av, 4, T);

  printf("%6d: MORRE HEROI %2d MISSAO %d\n", T, H, M);
}

void Missao(int T, int M, struct fprio_t *lef, struct heroi M_herois[], struct base M_bases[], struct missao M_missoes[], int *M_Ncompostosv)
{
  (M_missoes[M].tentativas)++;

  printf("%6d: MISSAO %4d TENT %3d HAB REQ: [ ", T, M, M_missoes[M].tentativas);
  cjto_imprime(M_missoes[M].hab);
  printf(" ]\n");
   
  int i;
  int BMP = -1;
  int BMP_d = INT_MAX;

  for(int i = 0; i < N_BASES; i++)
    if(cjto_contem(M_bases[i].hab, M_missoes[M].hab) && distancia(M_missoes[M].loc, M_bases[i].loc) < BMP_d)  //tenta encontrar a base mais proxima com o conjunto de habilidades necessário 
    {
      BMP = i;
      BMP_d = distancia(M_missoes[M].loc, M_bases[i].loc);
    }

  if(BMP != -1)
  {  
    for(i = 0; i < N_HEROIS; i++)                   //se a base encontrada for adequada aumenta a experiencia de seus heróis
      if(cjto_pertence(M_bases[BMP].pres, i))
        (M_herois[i].exp)++;

    M_missoes[M].cumprida = 1;    //marca a missão como cumprida
    (M_bases[BMP].missoes)++;
    
    printf("%6d: MISSAO %4d BASE %d DIST %5d HEROIS [ ", T, M, BMP, BMP_d);
    cjto_imprime(M_bases[BMP].pres);
    printf(" ]\n");

    for(i = 0; i < N_HEROIS; i++)           
      if(cjto_pertence(M_bases[BMP].pres, i))
      {
        printf("%6d: MISSAO %4d HEROI %2d HAB: [ ", T, M, i);
        cjto_imprime(M_herois[i].hab);
        printf(" ]\n");
      }

    printf("%6d: MISSAO %4d CUMPRIDA BASE %d HABS: [ ", T, M, BMP);
    cjto_imprime(M_bases[BMP].hab);
    printf(" ]\n");

    return;
  }

  //senão

  if((*M_Ncompostosv > 0) && (T % 2500 == 0))  //se há compostos v disponíveis e o tempo é multiplo de 2500
  {
    (*M_Ncompostosv)--;  //diminui o total de compostos v

    BMP = 0;                                                       
    int BMP_d = distancia(M_missoes[M].loc, M_bases[BMP].loc);

    for(i = 0; i < N_BASES; i++)                                   //encontra a BMP ignorando o conjunto de habilidades
      if(distancia(M_missoes[M].loc, M_bases[i].loc) < BMP_d)
      {
        BMP = i;
        BMP_d = distancia(M_missoes[M].loc, M_bases[i].loc);
      }

    for(i = 0; i < N_HEROIS; i++)                    //aumenta a experiencia dos herois na base
      if(cjto_pertence(M_bases[BMP].pres, i))
        (M_herois[i].exp)++;

    int her = -1;

    for(i = 0; i < N_HEROIS; i++)                     //seleciona um herói qualquer da base
      if(cjto_pertence(M_bases[BMP].pres, i))
      {
        her = i;
        break;
      }

    if(her != -1)     //se havia ao menos um heroi na base
    {
      for(i = 0; i < N_HEROIS; i++)                                                     //compara ele com os outros para achar o mais experiente
        if(cjto_pertence(M_bases[BMP].pres, i) && M_herois[i].exp > M_herois[her].exp)
          her = i;
      
      struct cjto_t *C = cjto_uniao(M_herois[her].hab, M_missoes[M].hab);  //heroi ganha as habilidades necessárias
      struct cjto_t *aux = M_herois[her].hab;
      M_herois[her].hab = C;
      cjto_destroi(aux);
      M_bases[BMP].hab = base_calc_hab(BMP, M_bases, M_herois, M_bases[BMP].hab);

      struct evento *morr = malloc(sizeof(struct evento));  //agenda a morte dele
      morr->T = T;
      morr->H = her;
      morr->B = BMP;
      morr->M = M;
      morr->D = -1;
      fprio_insere(lef, morr, 8, T);
      
      M_missoes[M].cumprida = 1;      //marca a missão como cumprida
      (M_bases[BMP].missoes)++;

      printf("%6d: MISSAO %4d BASE %d DIST %5d HEROIS [ ", T, M, BMP, BMP_d);
      cjto_imprime(M_bases[BMP].pres);
      printf(" ]\n");

      for(i = 0; i < N_HEROIS; i++)           
        if(cjto_pertence(M_bases[BMP].pres, i))
        {
          printf("%6d: MISSAO %4d HEROI %2d HAB: [ ", T, M, i);
          cjto_imprime(M_herois[i].hab);
          printf(" ]\n");
        }

      printf("%6d: MISSAO %4d CUMPRIDA BASE %d HABS: [ ", T, M, BMP);
      cjto_imprime(M_bases[BMP].hab);
      printf(" ]\n");

      return;
    }
  }

  //senão

  struct evento *miss = malloc(sizeof(struct evento));   //reagenda a missão
  miss->T = T + 24*60;
  miss->M = M;
  miss->H = -1;
  miss->B = -1;
  miss->D = -1;
  fprio_insere(lef, miss, 9, T + 24*60);

  printf("%6d: MISSAO %4d IMPOSSIVEL\n", T, M);
}



// --------------------------------------------------programa principal---------------------------------------------------------------------//

int main ()
{
  // iniciar o mundo, entidades e atributos

  srand(time(NULL));
  
  struct mundo M;

  M.Nherois = N_HEROIS;  //iniciando atributos do mundo
  M.Nbases = N_BASES;
  M.Nmissoes = N_MISSOES;
  M.Nhabilidades = N_HABILIDADES;
  M.Ncompostosv = N_COMPOSTOS_V;
  M.Tmundo = N_TAMANHO_MUNDO;
  M.relogio = T_INICIO;

  int i;

  for(i = 0; i < N_HEROIS; i++) //Inicialização de cada her´oi
  {
    (M.herois[i]).id = i;
    (M.herois[i]).exp = 0;
    (M.herois[i]).pac = (rand() % 101);
    (M.herois[i]).vel = (rand() % 451) + 50;
    (M.herois[i]).hab = cjto_aleat((rand() % 3) + 1, N_HABILIDADES);
    (M.herois[i]).vivo = 1;
  }

  for(i = 0; i < N_BASES; i++) //Inicialização de cada base
  {
    (M.bases[i]).id = i;
    ((M.bases[i]).loc).x = rand() % N_TAMANHO_MUNDO;
    ((M.bases[i]).loc).y = rand() % N_TAMANHO_MUNDO;
    (M.bases[i]).lot = (rand() % 8) + 3;
    (M.bases[i]).pres = cjto_cria(N_HEROIS);
    (M.bases[i]).esp = fila_cria();
    (M.bases[i]).hab = cjto_cria(N_HABILIDADES);
    (M.bases[i]).missoes = 0;
    (M.bases[i]).esp_max = 0;
  }

  for(i = 0; i < N_MISSOES; i++)  //Inicialização de cada missão
  {
    (M.missoes[i]).id = i;
    ((M.missoes[i]).loc).x = rand() % N_TAMANHO_MUNDO;
    ((M.missoes[i]).loc).y = rand() % N_TAMANHO_MUNDO;
    (M.missoes[i]).hab = cjto_aleat((rand() % 5) + 6, N_HABILIDADES);
    (M.missoes[i]).cumprida = 0;
    (M.missoes[i]).tentativas = 0;
  }

  //criar a fila de eventos futuros

  struct fprio_t *lef = fprio_cria();

  //eventos inicias

  struct evento **chega_ini = malloc(sizeof(struct evento *) * N_HEROIS); //chegada dos herois

  for(i = 0; i < N_HEROIS; i++)
  {
    (M.herois[i]).base = rand() % N_BASES;
    chega_ini[i] = malloc(sizeof(struct evento));
    (chega_ini[i])->T = rand() % 4321;
    (chega_ini[i])->H = i;
    (chega_ini[i])->B = (M.herois[i]).base;
    (chega_ini[i])->D = -1;
    (chega_ini[i])->M = -1;
    fprio_insere(lef, chega_ini[i], 1, (chega_ini[i])->T);
  }

  struct evento **missao = malloc(sizeof(struct evento *) * N_MISSOES); //agendamento das missões

  for(i = 0; i < N_MISSOES; i++)
  {
    missao[i] = malloc(sizeof(struct evento));
    (missao[i])->T = rand() % T_FIM_DO_MUNDO;
    (missao[i])->M = i;
    (missao[i])->H = -1;
    (missao[i])->B = -1;
    (missao[i])->D = -1;
    fprio_insere(lef, missao[i], 9, (missao[i])->T);
  }

  struct evento *fim = malloc(sizeof(struct evento)); //agendamento do fim
  fim->T = T_FIM_DO_MUNDO;
  fim->H = -1;
  fim->B = -1;
  fim->D = -1;
  fim->M = -1;
  fprio_insere(lef, fim, 10, T_FIM_DO_MUNDO);

  long ev_tratados = 0;

  int ev_tipo;

  struct evento *event;

  double tentativas = 0;

  //--------------------------------------------executar o laço de simulação------------------------------------------------------//

  while(M.relogio < T_FIM_DO_MUNDO)
  {
    event = fprio_retira(lef, &ev_tipo, &M.relogio);   
      
    //1º evento da lista de eventos futuros
    //atualização do relógio

    if(ev_tipo == 10)
      break;
    
    switch(ev_tipo)                     //caso tipo (ev) seja:
    {
      case 1:
        if(M.herois[event->H].vivo == 1)
          Chega(event->T, event->H, event->B, lef, M.herois, M.bases);
        break;
      case 2:
        if(M.herois[event->H].vivo == 1)
          Espera(event->T, event->H, event->B, lef, M.bases);
        break;
      case 3:
        if(M.herois[event->H].vivo == 1)
          Desiste(event->T, event->H, event->B, lef);
        break;
      case 4:
        Avisa(event->T, event->B, lef, M.herois, M.bases);
        break;
      case 5:
        if(M.herois[event->H].vivo == 1)
          Entra(event->T, event->H, event->B, lef, M.herois, M.bases);
        break;
      case 6:
        if(M.herois[event->H].vivo == 1)
          Sai(event->T, event->H, event->B, lef, M.herois, M.bases);
        break;
      case 7:
        if(M.herois[event->H].vivo == 1)
          Viaja(event->T, event->H, event->B, event->D, lef, M.herois, M.bases);
        break;
      case 8:
        if(M.herois[event->H].vivo == 1)
          Morre(event->T, event->H, event->B, event->M, lef, M.herois, M.bases);
        break;
      case 9:
        Missao(event->T, event->M, lef, M.herois, M.bases, M.missoes, &(M.Ncompostosv));
        tentativas++;
        break;
    }

    free(event);

    ev_tratados++;
  }

  //-----------------------------------------------destruir o mundo---------------------------------------------------------//

  free(fim);

  

  fprio_destroi(lef);

  free(chega_ini);
  free(missao);

  for(i = 0; i < N_HEROIS; i++)
  {
    if(M.herois[i].vivo == 1)
    {
      printf("HEROI %2d VIVO  PAC %3d VEL %4d EXP %4d HABS [", M.herois[i].id, M.herois[i].pac, M.herois[i].vel, M.herois[i].exp);
      cjto_imprime(M.herois[i].hab);
      printf("]\n");
    } 

    if(M.herois[i].vivo == 0)
    {
      printf("HEROI %2d MORTO PAC %3d VEL %4d EXP %4d HABS [", M.herois[i].id, M.herois[i].pac, M.herois[i].vel, M.herois[i].exp);
      cjto_imprime(M.herois[i].hab);
      printf("]\n");
    } 
  }

  for(i = 0; i < N_BASES; i++)
    printf("BASE %2d LOT %2d FILA MAX %2d MISSOES %d\n", M.bases[i].id, M.bases[i].lot, M.bases[i].esp_max, M.bases[i].missoes);
  
  printf("EVENTOS TRATADOS: %ld\n", ev_tratados);

  double missCump = 0;
  for(i = 0; i < N_MISSOES; i++)
    if(M.missoes[i].cumprida == 1)
      missCump++;

  printf("MISSOES CUMPRIDAS: %.f/%d (%.1f%%)\n", missCump, N_MISSOES, (100 * missCump) / N_MISSOES);

  int tentMin = (M.missoes[0]).tentativas;
  for(i = 1; i < N_MISSOES; i++)
    if((M.missoes[i]).tentativas < tentMin)
      tentMin = (M.missoes[i]).tentativas;
  
  int tentMax = (M.missoes[0]).tentativas;
  for(i = 1; i < N_MISSOES; i++)
    if((M.missoes[i]).tentativas > tentMax)
      tentMax = (M.missoes[i]).tentativas;

  printf("TENTATIVAS/MISSAO: MIN %d, MAX %d, MEDIA %.1f\n", tentMin, tentMax, (tentativas/N_MISSOES));

  double Nmortos = 0;
  for(i = 0; i < N_HEROIS; i++)
    if(M.herois[i].vivo == 0)
      Nmortos++;
  
  printf("TAXA MORTALIDADE: %.1f%%\n", (Nmortos * 100) / N_HEROIS);

   for(i = 0; i < N_HEROIS; i++) 
  {
    cjto_destroi((M.herois[i]).hab);
  }

  for(i = 0; i < N_BASES; i++) 
  {
    cjto_destroi((M.bases[i]).pres);
    fila_destroi((M.bases[i]).esp);
    cjto_destroi((M.bases[i]).hab);
  }

  for(i = 0; i < N_MISSOES; i++)  
  {
    cjto_destroi((M.missoes[i]).hab);
  }

  //fim//
  return (0) ;
}

