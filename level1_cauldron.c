#include <stdio.h>
#include <pthread.h>
#include "haunted_checks.h"

int has_eye_of_newt = 0;
int total_batches_added = 0;
pthread_mutex_t cauldron_lock = PTHREAD_MUTEX_INITIALIZER;

void* witch_brew(void* arg) {
    char* witch_name = (char*)arg;
    // 🎃 BUG: The check and cauldron_toss_newt() are not atomic!
    // TODO (OSTEP Ch. 28, 32): Use cauldron_lock to make this critical section atomic.
    pthread_mutex_lock(&cauldron_lock);
    if (has_eye_of_newt == 0) {
        cauldron_toss_newt(witch_name, &has_eye_of_newt, &total_batches_added);
    } else {
        printf("[%s] Sees Eye of Newt is already in the cauldron. Skipping.\n", witch_name);
    }
    pthread_mutex_unlock(&cauldron_lock);

    return NULL;
}

int main() {
    pthread_t witch1, witch2;
    pthread_create(&witch1, NULL, witch_brew, "Witch Hazel");
    pthread_create(&witch2, NULL, witch_brew, "Witch Agatha");
    pthread_join(witch1, NULL);
    pthread_join(witch2, NULL);

    if (total_batches_added != 1) {
        printf("💥 BOOOM! Cauldron overflowed! Batches added: %d (Expected: 1)\n", total_batches_added);
        return 1;
    }
    printf("🧪 Potion brewed to perfection!\n");
    return 0;
}
