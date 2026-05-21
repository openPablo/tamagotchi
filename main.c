#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

#define game_tick 5
#define sleep_time 20

typedef enum { SLEEP, EAT, WAIT } Input;
typedef enum { SLEEPING, IDLE, DEAD, HUNGRY, SLEEPDEPRIVED } State;
Input PLAYER_INPUT = WAIT;

struct Tamagotchi {
  time_t age;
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
void go_sleeping() { PLAYER_INPUT = SLEEP; }
void eat() { PLAYER_INPUT = EAT; }

int main() {
  signal(SIGUSR1, go_sleeping);
  signal(SIGUSR2, eat);
  time_t chronometer;
  struct Tamagotchi tamagotchi = {time(0), 255, 255, 0, IDLE};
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
      if (PLAYER_INPUT == SLEEP) {
        tamagotchi.state = SLEEPING;
        break;
      }
      if (PLAYER_INPUT == EAT) {
        tamagotchi.hunger -= 20;
        if (tamagotchi.hunger < 0) {
          tamagotchi.hunger = 0;
        }
      }
      lower(&tamagotchi.health);
      if (tamagotchi.health <= 0) {
        tamagotchi.state = DEAD;
      }
      break;
    case HUNGRY:
      if (PLAYER_INPUT == EAT) {
        tamagotchi.hunger -= 20;
        if (tamagotchi.hunger < 0) {
          tamagotchi.hunger = 0;
        }
      }
      if (PLAYER_INPUT == SLEEP) {
        tamagotchi.state = SLEEPING;
      }
      lower(&tamagotchi.health);
      if (tamagotchi.health <= 0) {
        tamagotchi.state = DEAD;
      }
      break;
    case IDLE:
      if (PLAYER_INPUT == EAT) {
        tamagotchi.hunger -= 20;
        if (tamagotchi.hunger < 0) {
          tamagotchi.hunger = 0;
        }
      }
      if (PLAYER_INPUT == SLEEP) {
        tamagotchi.state = SLEEPING;
      }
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
    printf("Your little tamagotchi has %d energy, %d hunger, %d health and is "
           "%.0f seconds old.\n",
           tamagotchi.energy, tamagotchi.hunger, tamagotchi.health,
           difftime(time(0), tamagotchi.age));
    sleep(game_tick);
  }
}
