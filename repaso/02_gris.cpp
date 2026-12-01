#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main() {
  Mat imagen(160, 320, CV_8UC3);
  const Vec3b verde(0, 255, 0);
  const Vec3b amarillo(0, 255, 255);
  for (int i = 0; i < imagen.rows; i++) {
    for (int j = 0; j < imagen.cols; j++) {
      if (j < imagen.cols / 2) {
        imagen.at<Vec3b>(i, j) = verde;
      } else {
        imagen.at<Vec3b>(i, j) = amarillo;
      }
    }
  }

  Mat grisPromedio(imagen.rows, imagen.cols, CV_8UC1);
  Mat grisPonderado(imagen.rows, imagen.cols, CV_8UC1);
  for (int i = 0; i < imagen.rows; i++) {
    for (int j = 0; j < imagen.cols; j++) {
      const Vec3b pixel = imagen.at<Vec3b>(i, j);
      grisPromedio.at<uchar>(i, j) = (pixel[0] + pixel[1] + pixel[2]) / 3;
      grisPonderado.at<uchar>(i, j) =
          0.114 * pixel[0] + 0.587 * pixel[1] + 0.299 * pixel[2];
    }
  }

  const int derecha = imagen.cols - 1;
  cout << "Promedio (izquierda, derecha): "
       << static_cast<int>(grisPromedio.at<uchar>(0, 0)) << ", "
       << static_cast<int>(grisPromedio.at<uchar>(0, derecha)) << '\n';
  cout << "Ponderado (izquierda, derecha): "
       << static_cast<int>(grisPonderado.at<uchar>(0, 0)) << ", "
       << static_cast<int>(grisPonderado.at<uchar>(0, derecha)) << '\n';

  imshow("Imagen BGR", imagen);
  imshow("Gris por promedio", grisPromedio);
  imshow("Gris ponderado", grisPonderado);
  waitKey(0);
  return 0;
}
