#ifndef AUDIO_PROCESSOR2_H
#define AUDIO_PROCESSOR2_H

#include <cstdint>
#include <tuple>
#include <vector>

class AudioProcessor {
public:
  static uint64_t
  embedDataInAudio(std::vector<double> &audioData,
                   const std::vector<unsigned char> &dataToEmbed,
                   const int &levels, int bitsLength);

  static std::vector<unsigned char>
  recoverDataFromAudio(const std::vector<double> &audioData, size_t dataSize,
                       uint64_t seed, int bitsLength);
};

#endif // AUDIO_PROCESSOR_H
