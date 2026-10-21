#ifndef HAUNTED_CHECKS_H
#define HAUNTED_CHECKS_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// ============================================================================
// 🧪 LEVEL 1 HELPERS: Bundles the 50ms delay with adding the Eye of Newt
// ============================================================================
static inline void cauldron_toss_newt(const char* witch_name, int* has_newt, int* batches) {
    printf("[%s] Sees cauldron needs Eye of Newt! Reaching into pouch...\n", witch_name);
    usleep(50000); // 50ms race window baked in!
    *has_newt = 1;
    (*batches)++;
    printf("[%s] Tossed Eye of Newt into the cauldron!\n", witch_name);
}

// ============================================================================
// ⚡ LEVEL 2 HELPERS: Bundles the spurious wakeup, stitching delay, and shock
// ============================================================================
typedef struct {
    int voltage_applied;
} Monster;

static int doc_delay_us = 50000;
static int igor_delay_us = 0;

static inline Monster* stitch_monster(pthread_mutex_t* lock, pthread_cond_t* cond) {
    usleep(doc_delay_us / 2);

    // Spurious wakeup BEFORE the monster is stitched! (Enforces 'while' over 'if')
    pthread_mutex_lock(lock);
    printf("[Lab Storm] 🌩️ Boom! Premature thunderclap rattles the switch (Spurious Wakeup)!\n");
    pthread_cond_broadcast(cond);
    pthread_mutex_unlock(lock);

    usleep(doc_delay_us);
    printf("[Dr. Frankenstein] Stitching complete! Placing monster on the slab...\n");
    Monster* m = (Monster*)malloc(sizeof(Monster));
    m->voltage_applied = 0;
    return m;
}

static inline void igor_approach_switch(void) {
    usleep(igor_delay_us);
}

// ============================================================================
// 🧛 LEVEL 3 HELPERS: Cape swirl delay + Verifies both locks are held
// ============================================================================
static int vampires_fed = 0;
static int cape_swirls = 0;

static inline void dramatic_cape_swirl(const char* name) {
    usleep(50000); // 50ms deadlock window baked in!
    __sync_fetch_and_add(&cape_swirls, 1);
}

static inline void feast_and_slumber(const char* vampire_name,
                                     pthread_mutex_t* key,
                                     pthread_mutex_t* chalice) {
    if (pthread_mutex_trylock(key) == 0) {
        pthread_mutex_unlock(key);
        printf("💥 CURSE TRIGGERED: [%s] does not hold coffin_key!\n", vampire_name);
        exit(1);
    }
    if (pthread_mutex_trylock(chalice) == 0) {
        pthread_mutex_unlock(chalice);
        printf("💥 CURSE TRIGGERED: [%s] does not hold blood_chalice!\n", vampire_name);
        exit(1);
    }
    printf("[%s] Drinking from the chalice and unlocking coffin! 🧛\n", vampire_name);
    vampires_fed++;
}

// ============================================================================
// 🧟 LEVEL 4 HELPERS: Zombie reach delay + Verifies both bone-forks are held
// ============================================================================
static int zombie_groans = 0;

static inline void zombie_groan_and_reach(int id) {
    usleep(10000); // 10ms circular-wait window baked in!
    __sync_fetch_and_add(&zombie_groans, 1);
}

static inline void eat_brains(int id, int helping, int max_helpings,
                              sem_t* left_fork, sem_t* right_fork, int* eaten_count) {
    if (sem_trywait(left_fork) == 0) {
        sem_post(left_fork);
        printf("💥 CURSE TRIGGERED: [Zombie %d] is eating without its LEFT fork!\n", id);
        exit(1);
    }
    if (sem_trywait(right_fork) == 0) {
        sem_post(right_fork);
        printf("💥 CURSE TRIGGERED: [Zombie %d] is eating without its RIGHT fork!\n", id);
        exit(1);
    }
    printf("[Zombie %d] 🧟 Eating brains! (Helping %d/%d)\n", id, helping, max_helpings);
    (*eaten_count)++;
    usleep(5000);
}

#endif // HAUNTED_CHECKS_H
