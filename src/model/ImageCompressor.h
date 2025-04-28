#include "waveletTransform.h"
#include <Eigen/Dense>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

class ImageCompressor {
public:
  // Función de compresión
  std::vector<std::vector<std::vector<std::string>>>
  compressImage(const cv::Mat &image, int levels = 3);

  // Función de descompresión
  cv::Mat decompressImage(
      const std::vector<std::vector<std::vector<std::string>>> &compressedData,
      int rows, int cols, int levels = 3);

  // Función para aplicar SVD a un canal de la imagen
  std::vector<std::vector<std::string>>
  applySVD(const std::vector<std::vector<double>> &channelData);

  Eigen::MatrixXd applySVDInverse(const Eigen::MatrixXd &U,
                                  const Eigen::MatrixXd &S,
                                  const Eigen::MatrixXd &V);
  // Función para realizar la Transformada Wavelet Discreta (DWT)
  std::vector<std::vector<double>>
  applyDWT(const std::vector<std::vector<double>> &imageData, int levels);

  // Función para realizar la Transformada Wavelet Inversa (IDWT)
  std::vector<std::vector<double>>
  applyIDWT(const std::vector<std::vector<double>> &compressedData, int levels);
};
