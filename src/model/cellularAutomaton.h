#ifndef CELLULAR_AUTOMATON_ENCRYPTION_H
#define CELLULAR_AUTOMATON_ENCRYPTION_H

#include <bitset>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

class CellularAutomaton {
public:
  // Applies Rule 31 cellular automaton for encryption
  static std::tuple<std::vector<int>, int, int>
  rule30(const std::vector<std::vector<std::vector<std::bitset<8>>>> &listBits);

  // Encrypts or decrypts blocks using the specified action and key
  static void
  encryptBlocks(std::vector<std::vector<std::vector<std::bitset<8>>>> &listBits,
                const std::vector<int> &key, const std::string &action);

  // Converts the list of bits into a single-byte representation
  static std::vector<unsigned char> colorToBytes(
      const std::vector<std::vector<std::vector<std::bitset<8>>>> &listBits);

  // Converts bytes back to the list of bits
  static std::vector<std::vector<std::vector<std::bitset<8>>>>
  bytesToColor(const std::vector<unsigned char> &byteList,
               std::pair<int, int> dimensions);

  // Reads dimensions from the binary file
  static std::pair<int, int> readDimensions(const std::string &keyFilePath);

  // Reads the encryption key from the binary file
  static std::vector<int> readKey(const std::string &keyFilePath);

private:
  CellularAutomaton() = default; // Prevent instantiation
};

#endif // CELLULAR_AUTOMATON_ENCRYPTION_H
