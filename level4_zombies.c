#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include "haunted_checks.h"

#define NUM_ZOMBIES 5
#define BRAINS_PER_ZOMBIE 3

sem_t bone_forks[NUM_ZOMBIES];
int brains_eaten[NUM_ZOMBIES] = {0};

int left(int p)  { return p; }
int right(int p) { return (p + 1) % NUM_ZOMBIES; }

void get_forks(int p) {
    // 🎃 BUG: All 5 zombies grab their LEFT fork first, causing circular wait!
    // TODO (OSTEP Ch. 31.6): Make Zombie 4 grab its RIGHT fork first, then LEFT.
    // Note: Keep zombie_groan_and_reach(p) between the two sem_wait calls!
    if (p == 3) {
        sem_wait(&bone_forks[right(p)]);
        printf("[Zombie %d] Waiting for right bone-fork (%d)...\n", p, right(p));
        sem_wait(&bone_forks[left(p)]);
        printf("[Zombie %d] Reaching for left bone-fork (%d)...\n", p, left(p));
        zombie_groan_and_reach(p);
    }
    else {
    printf("[Zombie %d] Reaching for left bone-fork (%d)...\n", p, left(p));
    sem_wait(&bone_forks[left(p)]);
    zombie_groan_and_reach(p);
    printf("[Zombie %d] Waiting for right bone-fork (%d)...\n", p, right(p));
    sem_wait(&bone_forks[right(p)]);}
}

void put_forks(int p) {
    sem_post(&bone_forks[left(p)]);
    sem_post(&bone_forks[right(p)]);
}

void* zombie_feast(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < BRAINS_PER_ZOMBIE; i++) {
        get_forks(id);
        eat_brains(id, i + 1, BRAINS_PER_ZOMBIE,
                   &bone_forks[left(id)], &bone_forks[right(id)], &brains_eaten[id]);
        put_forks(id);
    }
    return NULL;
}

int main() {
    pthread_t zombies[NUM_ZOMBIES];
    int ids[NUM_ZOMBIES];
    for (int i = 0; i < NUM_ZOMBIES; i++) {
        sem_init(&bone_forks[i], 0, 1);
        ids[i] = i;
    }
    for (int i = 0; i < NUM_ZOMBIES; i++) pthread_create(&zombies[i], NULL, zombie_feast, &ids[i]);
    for (int i = 0; i < NUM_ZOMBIES; i++) pthread_join(zombies[i], NULL);

    for (int i = 0; i < NUM_ZOMBIES; i++) {
        sem_destroy(&bone_forks[i]);
        if (brains_eaten[i] != BRAINS_PER_ZOMBIE) return 1;
    }
    if (zombie_groans != NUM_ZOMBIES * BRAINS_PER_ZOMBIE) {
        printf("💥 CURSE TRIGGERED: zombie_groan_and_reach() was skipped!\n");
        return 1;
    }
    printf("🧠 All 5 Zombies have feasted without deadlocking!\n");
    return 0;
}
