#include "fileHandler.h"
#include <bitset>
#include <fstream>
#include <iostream>
#include <sndfile.hh>
#include <vector>

cv::Mat FileHandler::imageProcess(const std::string &imagePath) {
  cv::Mat image = cv::imread(imagePath, cv::IMREAD_COLOR);
  if (image.empty()) {
    throw std::runtime_error("Error: Could not load image at " + imagePath);
  }
  return image;
}

void FileHandler::saveImageBitsToBinFile(
    const std::vector<std::vector<std::vector<std::bitset<8>>>> &imageBits,
    const std::string &outputFilePath) {

  std::ofstream out(outputFilePath, std::ios::binary);
  if (!out.is_open()) {
    std::cerr << "Error al abrir el archivo de salida: " << outputFilePath
              << std::endl;
    return;
  }

  // Recorrer la imagen y escribir cada bit como '0' o '1'
  for (const auto &row : imageBits) {
    for (const auto &pixel : row) {
      for (const auto &channel : pixel) {
        out << channel.to_string(); // Escribe los 8 bits del canal como string
                                    // "01010101"
      }
    }
  }

  out.close();
  std::cout << "Bits guardados en: " << outputFilePath << std::endl;
}
std::vector<std::vector<std::vector<std::bitset<8>>>>
FileHandler::listBits(const std::string &imagePath) {
  cv::Mat img = imageProcess(imagePath);
  std::vector<std::vector<std::vector<std::bitset<8>>>> List_bit(
      img.rows, std::vector<std::vector<std::bitset<8>>>(
                    img.cols, std::vector<std::bitset<8>>(3)));

#pragma omp parallel for collapse(2)
  for (int i = 0; i < img.rows; i++) {
    for (int j = 0; j < img.cols; j++) {
      cv::Vec3b pixel = img.at<cv::Vec3b>(i, j);
      for (int k = 0; k < 3; k++) {
        List_bit[i][j][k] = std::bitset<8>(pixel[k]);
      }
    }
  }
  return List_bit;
}

bool FileHandler::extractAudio(const std::string &videoPath,
                               const std::string &outputAudioPath) {
  std::string command =
      "ffmpeg -i " + videoPath + " -map 0:a:0 -q:a 0 " + outputAudioPath;
  int result = std::system(command.c_str());

  return result == 0;
}

// Carga el archivo de audio en un vector de amplitudes (usando libsndfile)

std::vector<double> FileHandler::loadAudioData(const std::string &audioPath,
                                               int &sampleRate, int &channels,
                                               int &totalSamples) {
  // Abrir archivo de audio
  SndfileHandle audioFile(audioPath);
  if (audioFile.error()) {
    throw std::runtime_error("Error opening audio file: " + audioPath);
  }

  // Obtener información del archivo
  size_t numFrames = audioFile.frames();
  sampleRate = audioFile.samplerate();
  channels = audioFile.channels();
  totalSamples = channels * numFrames;

  // Leer datos del archivo
  std::vector<int16_t> buffer(numFrames * channels);
  audioFile.read(buffer.data(), buffer.size());

  // Convertir datos a formato flotante y almacenar en un vector unidimensional
  std::vector<double> audioData(buffer.size());
  for (size_t i = 0; i < buffer.size(); i++) {
    audioData[i] = static_cast<double>(buffer[i]) / 32767.0;
  }

  // Imprimir información del archivo de audio
  std::cout << "Audio File: " << audioPath << std::endl;
  std::cout << "Sample Rate: " << sampleRate << " Hz" << std::endl;
  std::cout << "Channels: " << channels << std::endl;
  std::cout << "Total Frames: " << numFrames << std::endl;
  std::cout << "Total Samples: " << buffer.size() << std::endl;
  std::cout << "Duration: " << static_cast<double>(numFrames) / sampleRate
            << " seconds" << std::endl;

  return audioData;
}

void FileHandler::saveAudioData(const std::string &outputPath,
                                const std::vector<double> &audioData,
                                int sampleRate, int channels) {
  // Validar datos de entrada
  if (audioData.empty() || channels <= 0 || audioData.size() % channels != 0) {
    throw std::invalid_argument("Invalid audio data or channel configuration.");
  }

  size_t numFrames = audioData.size() / channels;

  // Crear archivo de salida
  SndfileHandle file(outputPath, SFM_WRITE, SF_FORMAT_WAV | SF_FORMAT_PCM_16,
                     channels, sampleRate);

  if (file.error()) {
    throw std::runtime_error("Error creating audio file: " + outputPath);
  }

  // Convertir y escribir datos intercalados
  std::vector<int16_t> interleavedData(audioData.size());
  for (size_t i = 0; i < numFrames; i++) {
    for (int ch = 0; ch < channels; ch++) {
      interleavedData[i * channels + ch] = static_cast<int16_t>(std::clamp(
          audioData[i * channels + ch] * 32767.0, -32768.0, 32767.0));
    }
  }

  // Escribir datos al archivo
  sf_count_t framesWritten =
      file.write(interleavedData.data(), interleavedData.size());
  if (framesWritten != static_cast<sf_count_t>(interleavedData.size())) {
    throw std::runtime_error("Error writing audio data to file.");
  }

  std::cout << "Audio file saved successfully: " << outputPath << std::endl;
}
void FileHandler::saveBinaryKey(const std::string &filePath,
                                const std::vector<int> &dataKey) {
  std::ofstream file(filePath, std::ios::binary);
  if (!file) {
    throw std::runtime_error(
        "Error: Could not open file to save binary data at " + filePath);
  }

  // Guardar clave
  file.write(reinterpret_cast<const char *>(dataKey.data()),
             dataKey.size() * sizeof(int));

  file.close();
  std::cout << "Data successfully saved to " << filePath << std::endl;
}
void FileHandler::saveBinaryData(const std::string &filePath,
                                 const std::vector<int> &dataKey, int rows,
                                 int cols, size_t dataSize, uint64_t seed) {
  std::ofstream file(filePath, std::ios::binary);
  if (!file) {
    throw std::runtime_error(
        "Error: Could not open file to save binary data at " + filePath);
  }

  // Guardar clave
  file.write(reinterpret_cast<const char *>(dataKey.data()),
             dataKey.size() * sizeof(int));

  // Guardar dimensiones
  file.write(reinterpret_cast<const char *>(&rows), sizeof(int));
  file.write(reinterpret_cast<const char *>(&cols), sizeof(int));

  // Guardar tamaño de datos
  file.write(reinterpret_cast<const char *>(&dataSize), sizeof(size_t));

  file.write(reinterpret_cast<const char *>(&seed), sizeof(size_t));

  file.close();
  std::cout << "Data successfully saved to " << filePath << std::endl;
}

std::tuple<std::vector<int>, int, int, size_t, uint64_t>
FileHandler::extractBinaryData(const std::string &filePath) {
  std::ifstream file(filePath, std::ios::binary);
  if (!file) {
    throw std::runtime_error(
        "Error: Could not open file to extract binary data at " + filePath);
  }

  // Leer en el MISMO ORDEN que se escribió
  // 1. Leer clave primero
  std::vector<int> key;

  // Primero leemos los elementos individuales para saber el tamaño de la clave
  file.seekg(0, std::ios::end);
  size_t totalSize = file.tellg();
  size_t fixedDataSize = 2 * sizeof(int) + sizeof(size_t) + sizeof(uint64_t);

  if (totalSize < fixedDataSize) {
    throw std::runtime_error("Error: File too small to contain all data");
  }

  size_t keySize = (totalSize - fixedDataSize) / sizeof(int);
  key.resize(keySize);

  // Volver al inicio y leer todo en orden
  file.seekg(0, std::ios::beg);
  file.read(reinterpret_cast<char *>(key.data()), keySize * sizeof(int));

  // 2. Leer rows y cols
  int rows, cols;
  file.read(reinterpret_cast<char *>(&rows), sizeof(int));
  file.read(reinterpret_cast<char *>(&cols), sizeof(int));

  // 3. Leer dataSize
  size_t dataSize;
  file.read(reinterpret_cast<char *>(&dataSize), sizeof(size_t));

  // 4. Leer seed (como uint64_t)
  uint64_t seed;
  file.read(reinterpret_cast<char *>(&seed), sizeof(uint64_t));

  file.close();

  return {key, rows, cols, dataSize, seed};
}

void FileHandler::imageReconstruction(
    const std::vector<std::vector<std::vector<std::bitset<8>>>> &List_bits,
    const std::string &savePath) {
  int width = List_bits[0].size();
  int height = List_bits.size();
  cv::Mat image = cv::Mat::zeros(width, height, CV_8UC3);

  for (int i = 0; i < image.rows; i++) {
    for (int j = 0; j < image.cols; j++) {
      cv::Vec3b &pixel = image.at<cv::Vec3b>(i, j);
      for (int k = 0; k < 3; k++) {
        pixel[k] = static_cast<uchar>(List_bits[i][j][k].to_ulong());
      }
    }
  }

  if (savePath == "E") {
    cv::imwrite(savePath, image);
    std::cout << "Imagen cifrada guardada.\n";
  } else {
    cv::imwrite(savePath, image);
    std::cout << "Imagen descifrada guardada.\n";
  }
}
