#include "LSBHandler.h"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

// // Incrustar un bit en el LSB de un coeficiente
// double LSBHandler::embedLSB(double coefficient, unsigned char bit,
//                             double scaleFactor) {
//   // Escalar el coeficiente a un número entero
//   int scaledCoeff = static_cast<int>(std::round(coefficient * scaleFactor));
//
//   // Limpiar el LSB
//   scaledCoeff &= ~1;
//
//   // Incrustar el bit en el LSB
//   scaledCoeff |= bit;
//
//   // Restaurar al formato de punto flotante
//   return static_cast<double>(scaledCoeff) / scaleFactor;
// }
//
// // Extraer el LSB de un coeficiente
// unsigned char LSBHandler::extractLSB(double coefficient, double scaleFactor)
// {
//   // Escalar el coeficiente a un número entero
//   int scaledCoeff = static_cast<int>(std::round(coefficient * scaleFactor));
//
//   // Extraer el LSB
//   return scaledCoeff & 1;
// }

double LSBHandler::embedLSB(double coefficient, unsigned char bit,
                            double scaleFactor, int bitPosition) {
  // Validar el bit de entrada
  bit = (bit != 0) ? 1 : 0; // Asegurar que sea 0 o 1

  // Escalar el coeficiente a entero
  int64_t scaledCoeff =
      static_cast<int64_t>(std::round(coefficient * scaleFactor));

  if (bit != 0)
    scaledCoeff |= (1 << bitPosition); // Coloca 1 en esa posición
  else
    scaledCoeff &= ~(1 << bitPosition); // Limpia el bit en esa posición

  // Restaurar a punto flotante
  return static_cast<double>(scaledCoeff) / scaleFactor;
}

unsigned char LSBHandler::extractLSB(double coefficient, double scaleFactor,
                                     int bitPosition) {
  // Escalar el coeficiente a entero
  int scaledCoeff = static_cast<int>(std::round(coefficient * scaleFactor));

  // Extraer el bit en la posición deseada
  return (scaledCoeff >> bitPosition) & 1;
}

// Incrustar un byte en una secuencia de coeficientes
void LSBHandler::embedByteInCoefficients(const std::vector<int> &sequence,
                                         double *coefficients, int startIdx,
                                         const size_t &dataIdx,
                                         unsigned char byte,
                                         double scaleFactor) {
  for (int i = 0; i < 8; ++i) {
    int coefIdx = sequence[dataIdx + i];

    // Extraer el bit i-ésimo del byte
    unsigned char bit = (byte >> (7 - i)) & 1;

    // Incrustar el bit en el coeficiente correspondiente
    coefficients[coefIdx] =
        embedLSB(coefficients[coefIdx], bit, scaleFactor, 0);
  }
}

// Extraer un byte desde una secuencia de coeficientes
unsigned char LSBHandler::extractByteFromCoefficients(
    const std::vector<int> &sequence, double *coefficients, int startIdx,
    const size_t &dataIdx, double scaleFactor) {
  unsigned char byte = 0;

  for (int i = 0; i < 8; ++i) {
    int coefIdx = sequence[dataIdx + i];

    // Extraer el LSB y colocarlo en la posición adecuada
    unsigned char bit = extractLSB(coefficients[coefIdx], scaleFactor, 0);

    byte |= (bit << (7 - i));
  }

  return byte;
}

// Incrustar datos completos en coeficientes
void LSBHandler::embedData(const std::vector<int> &sequence,
                           double *coefficients, int startIdx, int endIdx,
                           const std::vector<unsigned char> &dataToEmbed,
                           double scaleFactor) {
  size_t dataIndex = 0; // Índice para el vector de datos a incrustar
  size_t coefIndex = 0;
  size_t totalCoefficients = endIdx - startIdx;

  // Recorrer cada byte de los datos
  while (coefIndex < dataToEmbed.size() && dataIndex + 8 <= sequence.size()) {
    // Incrustar el byte en los coeficientes
    embedByteInCoefficients(sequence, coefficients, coefIndex, dataIndex,
                            dataToEmbed[coefIndex], scaleFactor);
    coefIndex++;
    dataIndex += 8;
    // Avanzar al siguiente grupo de 8 coeficientes
  }

  if (coefIndex < dataToEmbed.size()) {
    std::cerr << "Error: Insufficient coefficients to embed the entire data!"
              << std::endl;
  }
}

// Extraer datos completos desde coeficientes
std::vector<unsigned char>
LSBHandler::extractData(const std::vector<int> &sequence, double *coefficients,
                        int startIdx, int endIdx, size_t &dataSize,
                        double scaleFactor) {
  std::vector<unsigned char> extractedData;
  extractedData.reserve(dataSize);

  size_t dataIndex = 0;
  size_t coefIndex = 0;
  size_t totalCoefficients = endIdx - startIdx;

  // Recuperar datos de los coeficientes
  while (extractedData.size() < dataSize && dataIndex + 8 <= sequence.size()) {
    size_t currentDataIdx = dataIndex;

    // Extraer un byte de los coeficientes
    extractedData.push_back(extractByteFromCoefficients(
        sequence, coefficients, coefIndex, currentDataIdx, scaleFactor));

    coefIndex++;
    dataIndex += 8;
    // Avanzar al siguiente grupo de 8 coeficientes
  }

  if (extractedData.size() < dataSize) {
    std::cerr << "Error: Not enough coefficients to recover the entire data!"
              << std::endl;
  }

  return extractedData;
}
