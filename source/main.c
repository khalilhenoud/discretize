/**
 * @file main.c
 * @author khalilhenoud@gmail.com
 * @brief discretization, basically stair stepping floating values.
 * @version 0.1
 * @date 2025-08-24
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

#define TOTAL       30
#define DIGITS      3
#define STEPS       32

double pow(double value, double power)
{
    double total = value;
    while (--power)
        total *= value;
    return total;
}

float discretize(float value, uint32_t steps, uint32_t digits)
{
  steps = steps < 1 ? 1 : steps;
  {
    float mult = pow(10.f, digits);
    float delta = 1.f / (float)steps;
    float sdelta = delta * mult;
    float delta_half = 0.5f * delta;
    float sdelta_half = delta_half * mult;

    float converted = (value - (int32_t)value) * mult;
    int32_t interim = (int32_t)((converted + sdelta_half) / sdelta);
    float fval = ((int32_t)(interim * sdelta)) / mult; 
    float discretized = ((int32_t)value) + fval;
    return discretized;
  }
}

int32_t main()
{
    // Seed the random number generator
    // srand(time(0));
    float values[TOTAL] = { 0.f };
    for (uint32_t i = 0; i < TOTAL; ++i)
      values[i] = rand() % TOTAL + (float)rand() / RAND_MAX;

    uint32_t digits = DIGITS;
    uint32_t steps = STEPS;
    steps = steps < 1 ? 1 : steps;
    float mult = pow(10.f, digits);
    float delta = 1.f / (float)steps;
    float sdelta = delta * mult;
    float delta_half = 0.5f * delta;
    float sdelta_half = delta_half * mult;
    
    printf("init\n----\n");
    printf("steps: %u, digits: %u\n", steps, digits);
    printf("delta: %f, sdelta: %f\n", delta, sdelta);
    printf("half_delta: %f, sdelta_half: %f\n", delta_half, sdelta_half);
    printf("half_delta * 2 * steps: %f\n", delta_half * steps * 2);
    printf("\n");

    for (uint32_t i = 0; i < TOTAL; ++i) {
      // just for debugging...
      float converted = (values[i] - (int32_t)values[i]) * mult;
      int32_t interim = (int32_t)((converted + sdelta_half) / sdelta);
      float fval = ((int32_t)(interim * sdelta)) / mult;
      printf(
        "%10f -> %6.1f, interim: %5i, fval: %5f, discretized: %5.3f\n", 
        values[i], converted, interim, fval, 
        discretize(values[i], steps, digits));  // the function in question
    }

    return 0;
}