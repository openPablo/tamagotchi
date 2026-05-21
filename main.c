#include <stdint.h>
#include <unistd.h>

#define game_tick 5
#define sleep_time 20

typedef enum { SLEEPING, IDLE, DEAD, HUNGRY, SLEEPDEPRIVED } State;
struct Tamagotchi {
  int age;
  uint8_t health;
  uint8_t energy;
  uint8_t hunger;
  int state;
};
void lower(uint8_t *stat) {
  if (*stat > 0) {
    *stat -= 1;
  }
}
void higher(uint8_t *stat) {
  if (*stat < 255) {
    *stat += 1;
  }
}
int main() {
  struct Tamagotchi tamagotchi = {0, 255, 255, 0, IDLE};
  int sleeptimer = sleep_time;
  for (;;) {
    switch (tamagotchi.state) {
    case SLEEPING:
      higher(&tamagotchi.health);
      higher(&tamagotchi.energy);
      sleeptimer -= 1;
      if (sleeptimer <= 0) {
        tamagotchi.state = IDLE;
      }
      break;
    case DEAD:
      break;
    case SLEEPDEPRIVED:
      lower(&tamagotchi.health);
      if (tamagotchi.health <= 0) {
        tamagotchi.state = DEAD;
      }
      break;
    case HUNGRY:
      lower(&tamagotchi.health);
      if(tamagotchi.health <= 0) {
        tamagotchi.state = DEAD
      }
      break;
    case IDLE:
      higher(&tamagotchi.hunger);
      if (tamagotchi.hunger == 255) {
        tamagotchi.state = HUNGRY;
        break;
      }
      lower(&tamagotchi.energy);
      if (tamagotchi.energy == 0) {
        tamagotchi.state = SLEEPDEPRIVED;
      }
      break;
    }

    tamagotchi.age += 1;
    sleep(game_tick);
  }
}
