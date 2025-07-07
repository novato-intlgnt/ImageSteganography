#include "stegoController.h"
#include "./../model/audioProcessor.h"
#include "./../model/cellularAutomaton.h"
#include "./../model/dataProcessor.h"
#include "./../utils/fileHandler.h"
#include "./../utils/metrics.h"
#include <bitset>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

StegoController::StegoController() {}

bool StegoController::startEmbedding(const std::string &videoFile,
                                     const std::string &imageFile) {

  std::vector<int> key;
  int height = 0, width = 0;
  std::vector<unsigned char> recoveredData;
  std::vector<std::vector<std::vector<std::bitset<8>>>> listBits =
      FileHandler::listBits(imageFile);
  std::vector<std::vector<std::vector<std::bitset<8>>>> codedData;

  int levels = 4;
  int sampleRate, channels, totalSamples;
  size_t dataSize = 0;
  int seed = 0;
  std::string fileName;
  auto imageData = std::vector<unsigned char>();
  auto audioData = std::vector<double>();

  // 🔐 ENCRYPTION block
  Metrics::measure("🔐 Full encryption process", [&]() {
    auto [key, height, width] = Metrics::measure(
        "Generating key with Rule 30", CellularAutomaton::rule30, listBits);

    Metrics::measure("Encrypting blocks with Rule 30 key",
                     CellularAutomaton::encryptBlocks, listBits, key, "E");

    imageData = DataProcessor::colorToBytes(listBits);
    int bitsLength = height * width * 24;

    audioData = FileHandler::loadAudioData(videoFile, sampleRate, channels,
                                           totalSamples);

    std::filesystem::path p(videoFile);
    fileName = p.stem().string();

    bool suitable = DataProcessor::isAudioSuitableForEmbedding(
        totalSamples, levels, width, height);
    if (!suitable) {
      std::cerr << "Audio not suitable for embedding\n";
      exit(1);
    }

    seed = Metrics::measure("Embedding the image bits in audio",
                            AudioProcessor::embedDataInAudio, audioData,
                            imageData, levels, bitsLength);

    dataSize = imageData.size();

    FileHandler::saveBinaryData("./../data.bin", key, height, width, dataSize,
                                seed);
    FileHandler::saveBinaryKey("./../onlyKey.txt", key);
    FileHandler::saveAudioData("./../proofs/" + fileName + "Enc.wav", audioData,
                               sampleRate, channels);
    FileHandler::imageReconstruction(listBits, "./../proofs/imageCoded_" +
                                                   fileName + ".png");
  });

  // 🔓 DECRYPTION block
  Metrics::measure("🔓 Full decryption process", [&]() {
    int bitsLength = height * width * 24;

    recoveredData = Metrics::measure("Recovering the image bits from audio",
                                     AudioProcessor::recoverDataFromAudio,
                                     audioData, dataSize, seed, bitsLength);

    codedData = DataProcessor::bytesToColor(recoveredData, height, width);

    Metrics::measure("Decrypting blocks with Rule 30 key",
                     CellularAutomaton::encryptBlocks, codedData, key, "D");

    FileHandler::imageReconstruction(codedData, "./../proofs/imageDecoded_" +
                                                    fileName + ".png");
  });

  return true;
}
void StegoController::retrieveData(const std::string &videoFile) {
  // int sampleRate, channels;
  // auto audioData = FileHandler::loadAudioData("./../audioModified.wav",
  //                                             sampleRate, channels);
  // auto [key, height, width, dataSize] =
  //     FileHandler::extractBinaryData("./../data.bin");
  //
  // std::vector<unsigned char> recoveredData =
  //     AudioProcessor::recoverDataFromAudio(audioData, dataSize);
  // std::vector<std::vector<std::vector<std::string>>> codedData =
  //     DataProcessor::bytesToColor(recoveredData, height, width);
  //
  // CellularAutomaton::encryptBlocks(codedData, key, "D");
  //
  // // Guardar audio modificado
  // FileHandler::saveAudioData("./../audioEnc.wav", audioData, sampleRate,
  //                            channels);
  //
  // FileHandler::imageReconstruction(codedData, "./../imageDecoded.png");
  // std::cout << "Audio saved to " << "./../audioEnc.wav" << " with " <<
  // channels
  //           << " channels.\n"
  //           << " image has " << dataSize;
}
// void StegoController::retrieveData(const std::string &videoFile) {
//   int sampleRate, channels;
//   auto audioData =
//       FileHandler::loadAudioData("./../audioEnc.wav", sampleRate, channels);
//   size_t dataSize = 691200;
//
//   // std::vector<unsigned char> recoveredData =
//   //     AudioProcessor::recoverDataFromAudio(audioData, channels, dataSize);
//
//   std::vector<unsigned char> recoveredData =
//       AudioProcessor::recoverDataFromAudio(audioData, dataSize);
//
//   FileHandler::saveDataAsImage(recoveredData, "./../imageDecoded.png", 480,
//   480,
//                                3);
// }
//
// void StegoController::verifyResults() { std::cout << "verificando"; }
