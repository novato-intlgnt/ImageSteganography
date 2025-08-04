#ifndef LSB_HANDLER_H
#define LSB_HANDLER_H

#include <cstddef>
#include <vector>

class LSBHandler {
public:
  // // Incrustar un bit en el LSB de un coeficiente
  // static double embedLSB(double coefficient, unsigned char bit,
  //                        double scaleFactor = 1e6);
  //
  // // Extraer el LSB de un coeficiente
  // static unsigned char extractLSB(double coefficient, double scaleFactor =
  // 1e6);

  static double embedLSB(double coefficient, unsigned char bit,
                         double scaleFactor, int bitPosition);

  static unsigned char extractLSB(double coefficient, double scaleFactor = 1e6,
                                  int bitPosition = 0);

  // Incrustar un byte en una secuencia de coeficientes
  static void embedByteInCoefficients(const std::vector<int> &sequence,
                                      double *coefficients, int startIdx,
                                      const size_t &dataIdx, unsigned char byte,
                                      double scaleFactor = 1e6);

  // Extraer un byte desde una secuencia de coeficientes
  static unsigned char
  extractByteFromCoefficients(const std::vector<int> &sequence,
                              double *coefficients, int startIdx,
                              const size_t &dataIdx, double scaleFactor = 1e6);

  // Incrustar datos completos en coeficientes
  static void embedData(const std::vector<int> &sequence, double *coefficients,
                        int startIdx, int endIdx,
                        const std::vector<unsigned char> &dataToEmbed,
                        double scaleFactor = 1e6);

  // Extraer datos completos desde coeficientes
  static std::vector<unsigned char>
  extractData(const std::vector<int> &sequence, double *coefficients,
              int startIdx, int endIdx, size_t &dataSize,
              double scaleFactor = 1e6);
};

#endif // LSB_HANDLER_H
