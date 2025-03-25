#include "chaosGenerator.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <vector>

std::tuple<std::vector<int>, double, double>
ChaosGenerator::generateRandomSequence(int startCoef, int endCoef, int length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  // Generador de números aleatorios
  std::mt19937 gen(std::random_device{}());
  std::uniform_real_distribution<> seedDist(0.01, 0.99);
  std::uniform_real_distribution<> rDist(3.7, 4.0);

  // Valores iniciales
  double initialSeed = seedDist(gen);
  double r = rDist(gen);

  // Reservar memoria para la secuencia
  std::vector<double> sequence(length);
  sequence[0] = initialSeed;

  double minValue = sequence[0];
  double maxValue = sequence[0];

  // Generar la secuencia caótica y encontrar min/max en un solo paso
  for (size_t i = 1; i < length; i++) {
    sequence[i] = r * sequence[i - 1] * (1.0 - sequence[i - 1]);
    if (sequence[i] < minValue)
      minValue = sequence[i];
    if (sequence[i] > maxValue)
      maxValue = sequence[i];
  }

  std::vector<int> intSequence(length);

  // Normalización y conversión a enteros en un solo paso
  if (maxValue != minValue) {
    double range = maxValue - minValue;
    for (size_t i = 0; i < length; i++) {
      intSequence[i] = static_cast<int>(
          std::round(startCoef +
                     (endCoef - startCoef) * (sequence[i] - minValue) / range));
    }
  } else {
    std::fill(intSequence.begin(), intSequence.end(), startCoef);
  }

  return {intSequence, initialSeed, r};
}

std::vector<int> ChaosGenerator::regenerateSequence(int startCoef, int endCoef,
                                                    double seed, double r,
                                                    int length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  std::vector<double> sequence(length);
  sequence[0] = seed;

  double minValue = sequence[0];
  double maxValue = sequence[0];

  // Generar la secuencia caótica y calcular min/max en una sola pasada
  for (size_t i = 1; i < length; i++) {
    sequence[i] = r * sequence[i - 1] * (1.0 - sequence[i - 1]);
    if (sequence[i] < minValue)
      minValue = sequence[i];
    if (sequence[i] > maxValue)
      maxValue = sequence[i];
  }

  std::vector<int> intSequence(length);

  // Normalización y conversión a enteros en un solo paso
  if (maxValue != minValue) {
    double range = maxValue - minValue;
    for (size_t i = 0; i < length; i++) {
      intSequence[i] = static_cast<int>(
          std::round(startCoef +
                     (endCoef - startCoef) * (sequence[i] - minValue) / range));
    }
  } else {
    std::fill(intSequence.begin(), intSequence.end(), startCoef);
  }

  return intSequence;
}
