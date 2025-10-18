#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#define QUANTIDADE_FILOSFOS 5
#define FILOSOFO_ESQUERDA(id_filosofo) (((id_filosofo) + QUANTIDADE_FILOSFOS - 1) % QUANTIDADE_FILOSFOS)
#define FILOSOFO_DIREITA(id_filosofo)  (((id_filosofo) + 1) % QUANTIDADE_FILOSFOS)
#define PENSANDO 0
#define FAMINTO  1
#define COMENDO  2

int estado[QUANTIDADE_FILOSFOS];
pthread_mutex_t mutex;
pthread_mutex_t mutex_por_filosofo[QUANTIDADE_FILOSFOS];
pthread_t mesa[QUANTIDADE_FILOSFOS];
pthread_barrier_t barreira;

void *filosofo(void *param);
void pegar_garfo(int id_filosofo);
void devolver_garfo(int id_filosofo);
void fome(int id_filosofo);
void pensar(int id_filosofo);
void comer(int id_filosofo);

void *filosofo(void *param) {
    int id = *(int *)param;
    printf("O Filósofo %d foi criado com sucesso\n", id);
    fflush(stdout);
    pthread_barrier_wait(&barreira);
    while (true) {
        pensar(id);
        pegar_garfo(id);
        comer(id);
        devolver_garfo(id);
        usleep(1000);
    }
    return NULL;
}
void pegar_garfo(int id_filosofo) {
    pthread_mutex_lock(&mutex);
    printf("Filósofo %d está com fome e tentando pegar os garfos\n", id_filosofo);
    estado[id_filosofo] = FAMINTO;
    fome(id_filosofo);
    pthread_mutex_unlock(&mutex);
    pthread_mutex_lock(&mutex_por_filosofo[id_filosofo]);
}
void devolver_garfo(int id_filosofo) {
    pthread_mutex_lock(&mutex);
    printf("O filósofo %d devolveu os garfos\n", id_filosofo);
    estado[id_filosofo] = PENSANDO;
    fome(FILOSOFO_DIREITA(id_filosofo));
    fome(FILOSOFO_ESQUERDA(id_filosofo));
    pthread_mutex_unlock(&mutex);
}

void fome(int id_filosofo) {
    if (estado[id_filosofo] == FAMINTO &&
        estado[FILOSOFO_DIREITA(id_filosofo)] != COMENDO &&
        estado[FILOSOFO_ESQUERDA(id_filosofo)] != COMENDO) {
        printf("O Filósofo %d pode pegar os garfos para comer\n", id_filosofo);
        estado[id_filosofo] = COMENDO;
        pthread_mutex_unlock(&mutex_por_filosofo[id_filosofo]);
    }
}

void pensar(int id_filosofo) {
    int r = (rand() % 5) + 1;
    printf("O filósofo %d está pensando por %d segundos\n", id_filosofo, r);
    fflush(stdout);
    sleep(r);
}
void comer(int id_filosofo) {
    int r = (rand() % 5) + 1;
    printf("O filósofo %d está comendo por %d segundos\n", id_filosofo, r);
    fflush(stdout);
    sleep(r);
}
int main(void) {
    int status;
    int ids[QUANTIDADE_FILOSFOS];
    srand(static_cast<unsigned>(time(NULL)));
    pthread_mutex_init(&mutex, NULL);
    pthread_barrier_init(&barreira, NULL, QUANTIDADE_FILOSFOS);

    for (auto & i : mutex_por_filosofo) {
        pthread_mutex_init(&i, NULL);

        pthread_mutex_lock(&i);
    }
    for (int & i : estado) {
        i = PENSANDO;
    }
    for (int i = 0; i < QUANTIDADE_FILOSFOS; ++i) {
        ids[i] = i;
        status = pthread_create(&mesa[i], NULL, filosofo, &ids[i]);
        if (status) {
            printf("Erro na criação da thread %d, retornou código %d\n", i, status);
            return EXIT_FAILURE;
        }
    }
    for (unsigned long i : mesa) {
        pthread_join(i, NULL);
    }
    pthread_mutex_destroy(&mutex);
    for (auto & i : mutex_por_filosofo) {
        pthread_mutex_destroy(&i);
    }
    pthread_barrier_destroy(&barreira);
    return EXIT_SUCCESS;
}