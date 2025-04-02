#ifndef CHAOS_GENERATOR_H
#define CHAOS_GENERATOR_H

#include <cstdint>
#include <stdexcept>
#include <vector>

class PermuteGenerator {
public:
  /**
   * Generate a chaotic sequence using the logistic map.
   * @param initialSeed Initial value for the sequence (0 < initialSeed < 1).
   * @param r Control parameter (3.7 <= r <= 4.0).
   * @param length Length of the chaotic sequence to generate.
   * @return A vector containing the chaotic sequence.
   */
  static std::tuple<std::vector<int>, uint64_t>
  generatePermutation(int startCoef, int endCoef, int length);

  static std::vector<int> regeneratePermutation(int startCoef, int endCoef,
                                                uint64_t seed, size_t length);

private:
  PermuteGenerator() = default; // Prevent instantiation
};

#endif // CHAOS_GENERATOR_H
