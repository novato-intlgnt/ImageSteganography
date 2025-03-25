#ifndef AUDIO_PROCESSOR2_H
#define AUDIO_PROCESSOR2_H

#include <tuple>
#include <vector>

class AudioProcessor {
public:
  static std::tuple<double, double>
  embedDataInAudio(std::vector<double> &audioData,
                   const std::vector<unsigned char> &dataToEmbed,
                   const int &levels, int bitsSize);

  static std::vector<unsigned char>
  recoverDataFromAudio(const std::vector<double> &audioData, size_t dataSize,
                       double seed, double r, int bitsSize);
};

#endif // AUDIO_PROCESSOR_H
