#include "chaosGenerator.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <tuple>
#include <unordered_set>
#include <vector>

std::tuple<std::vector<int>, double, double>
ChaosGenerator::generateRandomSequence(int startCoef, int endCoef, int length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  // Generador de números aleatorios
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<> seedDist(0.01, 0.99);
  std::uniform_real_distribution<> rDist(3.7, 4.0);

  // Valores iniciales
  double initialSeed = seedDist(gen);
  double r = rDist(gen);

  std::vector<double> sequence(length);
  sequence[0] = initialSeed;
  double minValue = sequence[0], maxValue = sequence[0];

  // Generar la secuencia caótica
  for (size_t i = 1; i < length; i++) {
    sequence[i] = r * sequence[i - 1] * (1.0 - sequence[i - 1]);
    minValue = std::min(minValue, sequence[i]);
    maxValue = std::max(maxValue, sequence[i]);
  }

  // Normalización
  std::vector<int> normalizedSequence(length);
  double range = maxValue - minValue;
  for (size_t i = 0; i < length; i++) {
    normalizedSequence[i] = static_cast<int>(std::round(
        startCoef + (endCoef - startCoef) * (sequence[i] - minValue) / range));
  }

  // Mantener orden pero con valores únicos
  std::vector<int> uniqueSequence;
  std::unordered_set<int> seen;
  for (int val : normalizedSequence) {
    if (seen.insert(val).second) {
      uniqueSequence.push_back(val);
    }
  }

  // Asegurar que la longitud final sea correcta
  while (uniqueSequence.size() < length) {
    uniqueSequence.push_back(
        uniqueSequence[uniqueSequence.size() % seen.size()]);
  }

  return {uniqueSequence, initialSeed, r};
}

std::vector<int> ChaosGenerator::regenerateSequence(int startCoef, int endCoef,
                                                    double seed, double r,
                                                    int length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  std::vector<double> sequence(length);
  sequence[0] = seed;
  double minValue = sequence[0], maxValue = sequence[0];

  // Generar la secuencia caótica
  for (size_t i = 1; i < length; i++) {
    sequence[i] = r * sequence[i - 1] * (1.0 - sequence[i - 1]);
    minValue = std::min(minValue, sequence[i]);
    maxValue = std::max(maxValue, sequence[i]);
  }

  // Normalización
  std::vector<int> normalizedSequence(length);
  double range = maxValue - minValue;
  for (size_t i = 0; i < length; i++) {
    normalizedSequence[i] = static_cast<int>(std::round(
        startCoef + (endCoef - startCoef) * (sequence[i] - minValue) / range));
  }

  // Mantener orden pero con valores únicos
  std::vector<int> uniqueSequence;
  std::unordered_set<int> seen;
  for (int val : normalizedSequence) {
    if (seen.insert(val).second) {
      uniqueSequence.push_back(val);
    }
  }

  // Asegurar que la longitud final sea correcta
  while (uniqueSequence.size() < length) {
    uniqueSequence.push_back(
        uniqueSequence[uniqueSequence.size() % seen.size()]);
  }

  return uniqueSequence;
}
