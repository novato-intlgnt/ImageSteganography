#include "permutationGenerator.h"
#include "pcg_random.hpp"
#include <algorithm>
#include <random>
#include <tuple>
#include <vector>

// Genera una permutación de enteros en el rango [startCoef, endCoef]
std::tuple<std::vector<int>, uint64_t>
PermuteGenerator::generatePermutation(int startCoef, int endCoef, int length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  std::vector<int> sequence(length);

  // Llenar el vector con valores de [startCoef, endCoef]
  for (int i = 0; i < length; ++i) {
    sequence[i] = startCoef + i;
  }

  // Generar semilla aleatoria para PCG
  std::random_device rd;
  uint64_t seed =
      (static_cast<uint64_t>(rd()) << 32) | rd(); // Semilla de 64 bits

  // Configurar PCG con la semilla
  pcg32 rng(seed);

  // Aplicar Fisher-Yates para permutar los valores
  for (int i = length - 1; i > 0; --i) {
    std::uniform_int_distribution<int> dist(0, i);
    int j = dist(rng);
    std::swap(sequence[i], sequence[j]);
  }
  for (int i = 0; i < 1299; i++) {
    std::cout << sequence[i] << " ";
  }

  return {sequence, seed}; // Retorna la permutación y la semilla utilizada
}

// Regenera la misma secuencia dada una semilla específica
std::vector<int> PermuteGenerator::regeneratePermutation(int startCoef,
                                                         int endCoef,
                                                         uint64_t seed,
                                                         size_t length) {
  if (startCoef >= endCoef) {
    throw std::invalid_argument("El rango es inválido.");
  }

  std::vector<int> sequence(length);

  // Llenar el vector con valores de [startCoef, endCoef]
  for (int i = 0; i < length; ++i) {
    sequence[i] = startCoef + i;
  }

  // Configurar PCG con la misma semilla para regenerar la misma permutación
  pcg32 rng(seed);

  // Aplicar Fisher-Yates nuevamente con la misma semilla
  for (int i = length - 1; i > 0; --i) {
    std::uniform_int_distribution<int> dist(0, i);
    int j = dist(rng);
    std::swap(sequence[i], sequence[j]);
  }

  return sequence;
}
