#pragma once
// Gameplay tuning: edit these numbers and rebuild. The on-device Settings
// screen (difficulty) scales on top of them at runtime.

#define TUNE_FOOD_DRAIN 2          // FOOD lost per awake minute (normal difficulty)
#define TUNE_ENERGY_DRAIN 1        // ENE lost per awake minute
#define TUNE_POOP_CHANCE 15        // % chance per minute to poop (when FOOD > 40)

// Difficulty (Settings screen): 0 = easy, 1 = normal, 2 = hard
#define TUNE_EASY_FOOD_DRAIN 1
#define TUNE_HARD_FOOD_DRAIN 3
#define TUNE_EASY_POOP_CHANCE 8
#define TUNE_HARD_POOP_CHANCE 25
