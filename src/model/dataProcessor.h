#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H

#include <bitset>
#include <vector>

class DataProcessor {
public:
  // Converts the list of bits into a single-byte representation
  static std::vector<unsigned char> colorToBytes(
      const std::vector<std::vector<std::vector<std::bitset<8>>>> &listBits);

  // Converts bytes back to the list of bits
  static std::vector<std::vector<std::vector<std::bitset<8>>>>
  bytesToColor(const std::vector<unsigned char> &byteList, int rows, int cols);

  static bool isAudioSuitableForEmbedding(size_t totalSamples, int levels,
                                          int imageWidth, int imageHeight);
  static void addGaussianNoiseWithSNR(std::vector<double> &signal,
                                      double snr_db,
                                      bool clamp_to_range = true);

private:
  DataProcessor() = default; // Prevent instantiation
};

#endif // DATA_PROCESSOR_H
