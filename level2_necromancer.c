#include <stdio.h>
#include <pthread.h>
#include "haunted_checks.h"

Monster* monster = NULL;

// TODO (OSTEP Ch. 30, 32): Use ALL THREE of these to fix the order violation!
pthread_mutex_t lab_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t monster_ready = PTHREAD_COND_INITIALIZER;
int is_stitched = 0;

void* dr_frankenstein(void* arg) {
    Monster* stitched = stitch_monster(&lab_lock, &monster_ready);
    pthread_mutex_lock(&lab_lock);
    monster = stitched;
    is_stitched =1;
    pthread_cond_signal(&monster_ready);
    pthread_mutex_unlock(&lab_lock);
    // TODO: Lock lab_lock, assign monster = stitched, set is_stitched = 1,
    // signal monster_ready, and unlock!

    return NULL;
}

void* igor_pull_switch(void* arg) {
    igor_approach_switch();

    // 🎃 BUG: Igor doesn't wait for is_stitched.
    // TODO: Lock lab_lock, wait, shock monster, and unlock!
    pthread_mutex_lock(&lab_lock);
    while (is_stitched != 1) {
    pthread_cond_wait(&monster_ready,&lab_lock);}
    printf("[Igor] Pulling the lightning switch NOW!\n");
    monster->voltage_applied = 10000; // 💥 SEGFAULT if monster is NULL!
    printf("[Igor] IT'S ALIIIIVE! (%d Volts applied)\n", monster->voltage_applied);
    pthread_cond_signal(&monster_ready);
    pthread_mutex_unlock(&lab_lock);
    return NULL;
}

int run_experiment(int trial, int doc_us, int igor_us) {
    pthread_t doc, igor;
    monster = NULL;
    is_stitched = 0;
    doc_delay_us = doc_us;
    igor_delay_us = igor_us;

    printf("\n--- Experiment %d ---\n", trial);
    pthread_create(&doc, NULL, dr_frankenstein, NULL);
    pthread_create(&igor, NULL, igor_pull_switch, NULL);
    pthread_join(doc, NULL);
    pthread_join(igor, NULL);

    if (monster == NULL || monster->voltage_applied != 10000) return 1;
    free(monster);
    return 0;
}

int main() {
    if (run_experiment(1, 50000, 0) != 0) return 1; // Tests 'while' vs 'if' (spurious wakeup)
    if (run_experiment(2, 0, 50000) != 0) return 1; // Tests checking 'is_stitched' before waiting
    printf("\n⚡ Both experiments succeeded! Mesa semantics mastered!\n");
    return 0;
}
