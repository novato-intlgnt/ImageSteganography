#include "audioProcessor.h"
#include "LSBHandler.h"
#include "chaosGenerator.h"
#include "waveletTransform.h"
#include <cmath>
#include <iostream>
#include <tuple>
#include <utility>
#include <vector>
#include <wavelib.h>

std::tuple<int, int> getDetailsStartEnd(wt_object wtObj, int detailLevels) {
  int detailsStart = wtObj->length[0];
  int detailsEnd = detailsStart;
  for (int i = 1; i < detailLevels; i++) {
    detailsEnd += wtObj->length[i];
  }

  return {detailsStart, detailsEnd};
};

std::tuple<double, double>
AudioProcessor::embedDataInAudio(std::vector<double> &audioData,
                                 const std::vector<unsigned char> &dataToEmbed,
                                 const int &levels, int bitsSize) {

  // Descomponer el canal usando WaveletTransform
  auto wtObj = WaveletTransform::decomposeSignal(audioData, levels);

  // Definir los índices para los niveles de detalle de interés
  auto [levelNStart, levelNEnd] = getDetailsStartEnd(wtObj, 3);

  auto [sequence, seed, r] =
      ChaosGenerator::generateRandomSequence(levelNStart, levelNEnd, bitsSize);

  std::cout << "se termino caos\n";
  for (size_t i = 0; i < bitsSize; i++) {
    if (sequence[i] < levelNStart || sequence[i] > levelNEnd) {
      std::cout << sequence[i] << " ";
    }
  }
  std::cout << "\nSemilla: " << seed << " | r: " << r << "\n";
  std::cout << "se empezo lsb\n";
  // Incrustar en el nivel N y N-1 (últimos niveles de detalle)
  LSBHandler::embedData(sequence, wtObj->output, levelNStart, levelNEnd,
                        dataToEmbed,
                        /*scaleFactor=*/1e6);
  std::cout << "se termino lsb";
  // Reconstruir el canal usando WaveletTransform
  audioData = WaveletTransform::reconstructSignal(wtObj);
  return {seed, r};
}

std::vector<unsigned char>
AudioProcessor::recoverDataFromAudio(const std::vector<double> &audioData,
                                     size_t dataSize, double seed, double r,
                                     int bitsSize) {
  int levels = 4; // Número de niveles de descomposición
  std::vector<unsigned char> recoveredData;

  // Descomponer el canal usando WaveletTransform
  auto wtObj = WaveletTransform::decomposeSignal(audioData, levels);

  // Definir los índices para los niveles de detalle de interés
  auto [levelNStart, levelNEnd] = getDetailsStartEnd(wtObj, 3);

  size_t remainingData = dataSize - recoveredData.size();

  auto regeneratedSequence = ChaosGenerator::regenerateSequence(
      levelNStart, levelNEnd, seed, r, bitsSize);
  // Recuperar en los niveles N y N-1 (últimos niveles de detalle)
  recoveredData = LSBHandler::extractData(regeneratedSequence, wtObj->output,
                                          levelNStart, levelNEnd, remainingData,
                                          /*scaleFactor=*/1e6);

  std::cout << "Data recovery completed.\n";
  return recoveredData;
}
