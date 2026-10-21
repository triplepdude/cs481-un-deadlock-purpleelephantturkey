#include <stdio.h>
#include <pthread.h>
#include "haunted_checks.h"

pthread_mutex_t coffin_key = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t blood_chalice = PTHREAD_MUTEX_INITIALIZER;

void* dracula_routine(void* arg) {
    printf("[Dracula] Grabbing the Coffin Key...\n");
    pthread_mutex_lock(&coffin_key);
    dramatic_cape_swirl("Dracula");
    printf("[Dracula] Waiting for the Blood Chalice...\n");
    pthread_mutex_lock(&blood_chalice);

    feast_and_slumber("Dracula", &coffin_key, &blood_chalice);

    pthread_mutex_unlock(&blood_chalice);
    pthread_mutex_unlock(&coffin_key);
    return NULL;
}

void* nosferatu_routine(void* arg) {
    // 🎃 BUG: Nosferatu acquires locks in the opposite order of Dracula!
    // TODO (OSTEP Ch. 32.3): Fix the lock acquisition order to prevent circular wait.
    printf("[Nosferatu] Grabbing the Blood Chalice...\n");
    pthread_mutex_lock(&blood_chalice);
    dramatic_cape_swirl("Nosferatu");
    printf("[Nosferatu] Waiting for the Coffin Key...\n");
    pthread_mutex_lock(&coffin_key);

    feast_and_slumber("Nosferatu", &coffin_key, &blood_chalice);

    pthread_mutex_unlock(&coffin_key);
    pthread_mutex_unlock(&blood_chalice);
    return NULL;
}

int main() {
    pthread_t dracula, nosferatu;
    pthread_create(&dracula, NULL, dracula_routine, NULL);
    pthread_create(&nosferatu, NULL, nosferatu_routine, NULL);
    pthread_join(dracula, NULL);
    pthread_join(nosferatu, NULL);

    if (vampires_fed != 2 || cape_swirls != 2) return 1;
    printf("🦇 Both vampires have fed and gone to sleep before sunrise!\n");
    return 0;
}
