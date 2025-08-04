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
  std::vector<std::vector<std::vector<std::bitset<8>>>> listBits =
      FileHandler::listBits(imageFile);
  std::vector<std::vector<std::vector<std::bitset<8>>>> codedData;
  std::vector<unsigned char> recoveredData;

  int levels = 5;
  int sampleRate, channels, totalSamples;
  size_t dataSize = 0;
  uint64_t seed = 0;
  std::string proofTitle;
  std::vector<unsigned char> imageData;
  std::vector<double> audioData;

  std::filesystem::path imgPath(imageFile);
  std::string imgName = imgPath.stem().string(); // nombre de la imagen
  std::string outputDir = "./../proofs/proofNoised_" + imgName;

  if (!std::filesystem::exists(outputDir)) {
    std::filesystem::create_directory(outputDir);
    std::cout << "Carpeta de pruebas creada en: " << outputDir;
  } else {
    std::cout << "Carpeta de pruebas existe en: " << outputDir;
  }

  std::filesystem::path p(videoFile);
  std::string videoName = p.stem().string();
  proofTitle = videoName;

  // FileHandler::saveImageBitsToBinFile(listBits,
  // outputDir + "/" + imgName + "Bin.bin");
  // 🔐 ENCRYPTION block
  Metrics::measure("🔐 Full encryption process", "Global encrypt", [&]() {
    auto [_key, _height, _width] =
        Metrics::measure("Generating key with Rule 30", "Generate key",
                         CellularAutomaton::rule30, listBits);

    key = _key;
    height = _height;
    width = _width;

    Metrics::measure("Encrypting blocks with Rule 30 key", "Used ACC",
                     CellularAutomaton::encryptBlocks, listBits, key, "E");

    imageData = DataProcessor::colorToBytes(listBits);
    int bitsLength = height * width * 24;

    auto _audioData = FileHandler::loadAudioData(videoFile, sampleRate,
                                                 channels, totalSamples);
    audioData = _audioData;

    bool suitable = DataProcessor::isAudioSuitableForEmbedding(
        totalSamples, levels, width, height);
    if (suitable) {
      proofTitle = videoName + " -> No completed";
      std::cerr << "Audio not suitable for embedding\n";
      // return false;
    }

    auto _seed =
        Metrics::measure("Embedding the image bits in audio", "Embed image",
                         AudioProcessor::embedDataInAudio, audioData, imageData,
                         levels, bitsLength);

    auto _dataSize = imageData.size();

    seed = _seed;
    dataSize = _dataSize;

    DataProcessor::addGaussianNoiseWithSNR(audioData, 0.0005);

    std::cout << "Alto: " << height << ", Largo: " << width;
    FileHandler::saveBinaryData("./../data.bin", key, height, width, dataSize,
                                seed);

    FileHandler::saveAudioData(outputDir + "/" + videoName + "NoisedEnc.wav",
                               audioData, sampleRate, channels);
    FileHandler::imageReconstruction(listBits, outputDir + "/" + imgName +
                                                   "NoisedCoded_" + videoName +
                                                   ".png");
  });

  // 🔓 DECRYPTION block
  Metrics::measure("🔓 Full decryption process", "Global decrypt", [&]() {
    int bitsLength = height * width * 24;

    recoveredData =
        Metrics::measure("Recovering the image bits from audio",
                         "Recover image", AudioProcessor::recoverDataFromAudio,
                         audioData, dataSize, seed, bitsLength);

    std::vector<std::vector<std::vector<std::bitset<8>>>> codedData =
        DataProcessor::bytesToColor(recoveredData, height, width);

    codedData = DataProcessor::bytesToColor(recoveredData, height, width);

    Metrics::measure("Decrypting blocks with Rule 30 key", "Decoded image",
                     CellularAutomaton::encryptBlocks, codedData, key, "D");

    FileHandler::imageReconstruction(codedData, outputDir + "/" + imgName +
                                                    "NoisedDecoded_" +
                                                    videoName + ".png");
  });
  Metrics::saveMetricsToFile(outputDir + "/times_" + videoName + ".txt",
                             videoName);
  Metrics::clear();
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
