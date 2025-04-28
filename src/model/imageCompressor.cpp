#include "ImageCompressor.h"
#include "Eigen/SVD"
#include "waveletTransform.h"

std::vector<std::vector<std::vector<std::string>>>
ImageCompressor::compressImage(const cv::Mat &image, int levels) {
  int rows = image.rows;
  int cols = image.cols;
  std::vector<std::vector<std::vector<std::string>>> compressedData(3);

  // Dividir la imagen en 3 canales (R, G, B)
  std::vector<std::vector<std::vector<double>>> channels(
      3, std::vector<std::vector<double>>(rows, std::vector<double>(cols)));

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      channels[0][i][j] =
          static_cast<double>(image.at<cv::Vec3b>(i, j)[2]); // R
      channels[1][i][j] =
          static_cast<double>(image.at<cv::Vec3b>(i, j)[1]); // G
      channels[2][i][j] =
          static_cast<double>(image.at<cv::Vec3b>(i, j)[0]); // B
    }
  }

  // Aplicar DWT y SVD a cada canal
  for (int channel = 0; channel < 3; channel++) {
    // 1. Aplicar DWT
    auto dwtCoefficients = applyDWT(channels[channel], levels);

    // 2. Aplicar SVD sobre los coeficientes de DWT
    compressedData[channel] = applySVD(dwtCoefficients);
  }

  return compressedData;
}

cv::Mat ImageCompressor::decompressImage(
    const std::vector<std::vector<std::vector<std::string>>> &compressedData,
    int rows, int cols, int levels) {
  std::vector<std::vector<std::vector<double>>> decompressedChannels(3);

  // Descomprimir cada canal (R, G, B)
  for (int channel = 0; channel < 3; channel++) {
    // 1. Aplicar SVD inverso para reconstruir los coeficientes
    std::vector<std::vector<double>> channelData =
        applySVDInverse(compressedData[channel]);

    // 2. Aplicar IDWT para reconstruir la señal del canal
    decompressedChannels[channel] = applyIDWT(channelData, levels);
  }

  // Combinar los 3 canales para reconstruir la imagen
  cv::Mat decompressedImage(rows, cols, CV_8UC3);

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      decompressedImage.at<cv::Vec3b>(i, j)[0] =
          static_cast<uchar>(decompressedChannels[2][i][j]); // B
      decompressedImage.at<cv::Vec3b>(i, j)[1] =
          static_cast<uchar>(decompressedChannels[1][i][j]); // G
      decompressedImage.at<cv::Vec3b>(i, j)[2] =
          static_cast<uchar>(decompressedChannels[0][i][j]); // R
    }
  }

  return decompressedImage;
}

std::vector<std::vector<std::string>>
ImageCompressor::applySVD(const std::vector<std::vector<double>> &channelData) {
  int rows = channelData.size();
  int cols = channelData[0].size();

  Eigen::MatrixXd mat(rows, cols);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mat(i, j) = channelData[i][j];
    }
  }

  // Realizar la descomposición SVD
  Eigen::JacobiSVD<Eigen::MatrixXd, Eigen::ComputeThinU | Eigen::ComputeThinV>
      svd(mat);
  // Eigen::JacobiSVD<Eigen::MatrixXd> svd(mat, Eigen::ComputeThinU |
  // Eigen::ComputeThinV);
  Eigen::MatrixXd U = svd.matrixU();
  Eigen::MatrixXd S = svd.singularValues().asDiagonal();
  Eigen::MatrixXd Vt = svd.matrixV().transpose();

  std::vector<std::vector<std::string>> svdResult(
      rows + cols, std::vector<std::string>(cols));

  // Guardar los coeficientes SVD como cadenas
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      svdResult[i][j] = std::to_string(U(i, j));
    }
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      svdResult[rows + i][j] = std::to_string(S(i, j));
    }
  }

  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      svdResult[rows + cols + i][j] = std::to_string(Vt(i, j));
    }
  }

  return svdResult;
}

Eigen::MatrixXd ImageCompressor::applySVDInverse(const Eigen::MatrixXd &U,
                                                 const Eigen::MatrixXd &S,
                                                 const Eigen::MatrixXd &V) {
  // Reconstruir la imagen aproximada usando las matrices U, S y V
  Eigen::MatrixXd reconstructedImage = U * S * V.transpose();
  return reconstructedImage;
}
