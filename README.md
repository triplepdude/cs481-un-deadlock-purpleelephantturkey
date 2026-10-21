# 🎃 The Un-dead_lock Bug Hunt

Welcome to the Haunted Kernel! Three paranormal concurrency bugs from *Operating Systems: Three Easy Pieces* (Chapter 32) have possessed this repository. You have **30 minutes** to exorcise them.

- ❌ Don't use the Internet.
- ❌ Don't use ChatGPT, Copilot, Grok, Gemini, or any other large language model
- DO use [OSTEP Chapter 32, Common Concurrency Problems](https://pages.cs.wisc.edu/~remzi/OSTEP/threads-bugs.pdf)
- You can use:
    - [pthread_mutex_init(3)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3.html)
    - [pthread_mutex_lock(3p)](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html)
    - [pthread_mutex_destroy(3p)](https://man7.org/linux/man-pages/man3/pthread_mutex_destroy.3p.html)
    - [pthread_cond_init(3)](https://man7.org/linux/man-pages/man3/pthread_cond_init.3.html) **with examples!**
    - [pthread_cond_signal(3p)](https://man7.org/linux/man-pages/man3/pthread_cond_signal.3p.html)

## 🚀 Quick Start

1. Compile the haunted binaries:
   ```bash
   make

## 👻 The 3 Curses

* **Level 1 (`level1_cauldron.c`) - The Overflowing Cauldron (Atomicity Violation):**
  Two witches are brewing a potion. Only **1** batch of Eye of Newt should be added, but they keep double-dosing!
* **Level 2 (`level2_necromancer.c`) - The Premature Reanimation (Order Violation):**
  Igor is trying to shock the Monster's brain before Dr. Frankenstein has even summoned the body on the slab!
* **Level 3 (`level3_vampires.c`) - The Vampire Standoff (Deadlock):**
  Dracula and Nosferatu are fighting over the Coffin Key and the Blood Chalice. Neither will back down!
* **Bonus Level 4 (`level4_zombies.c`) - The Zombie Feast (Dining Philosophers):**
  Five hungry zombies are sitting around a graveyard table with five bone-forks (`sem_t`). 
  Every zombie grabs their left fork first and waits forever for their right fork! 
  Use Dijkstra's asymmetric solution (OSTEP Ch. 31.6) so all 5 zombies can feast.


## 📜 Rules of In-class-Exorcism

* You **MAY NOT** delete or modify any `usleep()` calls (they simulate spooky real-world delays).
* You **MAY NOT** change what the threads do—only how they synchronize using `pthread_mutex_t` and `pthread_cond_t`.
* All three tests must pass via `make test` to complete the lab!

## 💰 Win Prizes 🪦

* Commit and submit your changes to GitHub.
