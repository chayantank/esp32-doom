#pragma once

#include <Arduino.h>

static bool sound = false;

static const uint8_t dummy_snd[] = {0};

#define hit_wall_snd dummy_snd
#define shoot_snd dummy_snd
#define medkit_snd dummy_snd
#define get_key_snd dummy_snd
#define walk1_snd dummy_snd
#define walk2_snd dummy_snd

#define HIT_WALL_SND_LEN 0
#define SHOOT_SND_LEN 0
#define MEDKIT_SND_LEN 0
#define GET_KEY_SND_LEN 0
#define WALK1_SND_LEN 0
#define WALK2_SND_LEN 0

inline void sound_init() {}

inline void playSound(const uint8_t*, uint8_t)
{
    sound = true;
}

inline void setFrequency(uint16_t) {}

inline void off()
{
    sound = false;
}