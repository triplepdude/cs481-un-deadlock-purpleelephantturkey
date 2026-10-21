CC = gcc
CFLAGS = -Wall -pthread -g
TARGETS = level1_cauldron level2_necromancer level3_vampires level4_zombies

all: $(TARGETS)

level1_cauldron: level1_cauldron.c
	$(CC) $(CFLAGS) -o level1_cauldron level1_cauldron.c

level2_necromancer: level2_necromancer.c
	$(CC) $(CFLAGS) -o level2_necromancer level2_necromancer.c

level3_vampires: level3_vampires.c
	$(CC) $(CFLAGS) -o level3_vampires level3_vampires.c

level4_zombies: level4_zombies.c
	$(CC) $(CFLAGS) -o level4_zombies level4_zombies.c

test: all
	@echo "=========================================="
	@echo "🎃 RUNNING UN-DEAD_LOCK BUG HUNT TESTS 🎃"
	@echo "=========================================="
	@echo "\n--- Testing Level 1: The Cauldron ---"
	@timeout 2s ./level1_cauldron && echo "✅ Level 1 PASSED!" || echo "❌ Level 1 FAILED!"
	@echo "\n--- Testing Level 2: The Necromancer ---"
	@timeout 2s ./level2_necromancer && echo "✅ Level 2 PASSED!" || echo "❌ Level 2 FAILED!"
	@echo "\n--- Testing Level 3: The Vampires ---"
	@timeout 2s ./level3_vampires && echo "✅ Level 3 PASSED!" || echo "❌ Level 3 FAILED (Deadlocked)!"
	@echo "\n--- Testing Bonus Level 4: The Zombie Feast ---"
	@timeout 2s ./level4_zombies && echo "🧟 Bonus Level 4 PASSED!" || echo "❌ Bonus Level 4 FAILED (Zombies Starved)!"
	@echo "=========================================="

clean:
	rm -f $(TARGETS)
