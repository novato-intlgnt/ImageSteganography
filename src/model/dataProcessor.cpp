#include "dataProcessor.h"
#include <algorithm>
#include <bitset>
#include <cmath>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

void DataProcessor::addGaussianNoiseWithSNR(std::vector<double> &signal,
                                            double snr_db,
                                            bool clamp_to_range) {
  // 1. Calcular la potencia de la señal (asumiendo señal normalizada)
  double signal_power = 0.0;
  for (const auto &sample : signal) {
    signal_power += sample * sample;
  }
  signal_power /= signal.size();

  // 2. Calcular la potencia del ruido basada en la SNR deseada
  double snr_linear = std::pow(10.0, snr_db / 10.0);
  double noise_power = signal_power / snr_linear;
  double stddev = std::sqrt(noise_power); // Desviación estándar del ruido

  // 3. Generar ruido gaussiano (media = 0, stddev calculada)
  std::random_device rd;
  std::mt19937 generator(rd());
  std::normal_distribution<double> distribution(0.0, stddev);

  // 4. Añadir ruido a la señal
  for (auto &sample : signal) {
    sample += distribution(generator);
    if (clamp_to_range) {
      sample = std::clamp(sample, -1.0, 1.0); // Evitar clipping
    }
  }
}
std::vector<unsigned char> DataProcessor::colorToBytes(
    const std::vector<std::vector<std::vector<std::bitset<8>>>> &listBits) {
  std::vector<unsigned char> list_wb;
  int rows = listBits.size();
  int cols = listBits[0].size();

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      for (int channel = 0; channel < 3; channel++) {
        unsigned char value =
            static_cast<unsigned char>(listBits[i][j][channel].to_ulong());
        list_wb.push_back(value);
      }
    }
  }

  return list_wb;
}

std::vector<std::vector<std::vector<std::bitset<8>>>>
DataProcessor::bytesToColor(const std::vector<unsigned char> &byteList,
                            int rows, int cols) {
  std::vector<std::vector<std::vector<std::bitset<8>>>> listBits(
      rows, std::vector<std::vector<std::bitset<8>>>(
                cols, std::vector<std::bitset<8>>(3)));

  int contador = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      for (int channel = 0; channel < 3; channel++) {
        listBits[i][j][channel] = std::bitset<8>(byteList[contador]);
        contador++;
      }
    }
  }

  return listBits;
}

bool DataProcessor::isAudioSuitableForEmbedding(size_t totalSamples, int levels,
                                                int imageWidth,
                                                int imageHeight) {
  if (levels <= 0) {
    throw std::invalid_argument("Number of levels must be greater than 0.");
  }

  // Total de bits a incrustar en la imagen (8 bits por cada byte/píxel de la
  // imagen)
  size_t totalImageBits = imageWidth * imageHeight * 24;

  // Calcular coeficientes disponibles en los últimos dos niveles
  size_t coefficientsLevelN =
      totalSamples / static_cast<size_t>(std::pow(2, levels));
  size_t coefficientsLevelNMinus1 =
      totalSamples / static_cast<size_t>(std::pow(2, levels - 1));

  size_t totalAvailableCoefficients =
      coefficientsLevelN + coefficientsLevelNMinus1;

  std::cout << "Audio Analysis:" << std::endl;
  std::cout << "Total Samples: " << totalSamples << std::endl;
  std::cout << "Decomposition Levels: " << levels << std::endl;
  std::cout << "Coefficients at Level N: ~" << coefficientsLevelN << std::endl;
  std::cout << "Coefficients at Level N-1: ~" << coefficientsLevelNMinus1
            << std::endl;
  std::cout << "Total Available Coefficients (Level N + N-1): ~"
            << totalAvailableCoefficients << std::endl;
  std::cout << "Bits Required for Image in 3 channel(RGB): " << totalImageBits
            << std::endl;

  // Verificar si los coeficientes disponibles son suficientes
  if (totalAvailableCoefficients >= totalImageBits) {
    std::cout << "Result: The audio is suitable for embedding the image."
              << std::endl;
    return true;
  } else {
    std::cout << "Result: The audio is NOT suitable for embedding the image."
              << std::endl;
    return false;
  }
}
