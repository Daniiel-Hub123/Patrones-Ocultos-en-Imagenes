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

  Mat hsv;
  cvtColor(imagen, hsv, COLOR_BGR2HSV);
  const Vec3b pixelVerde = hsv.at<Vec3b>(0, 0);
  const Vec3b pixelAmarillo = hsv.at<Vec3b>(0, imagen.cols - 1);
  cout << "Verde (H, S, V): " << static_cast<int>(pixelVerde[0]) << ", "
       << static_cast<int>(pixelVerde[1]) << ", " << static_cast<int>(pixelVerde[2]) << '\n';
  cout << "Amarillo (H, S, V): " << static_cast<int>(pixelAmarillo[0]) << ", "
       << static_cast<int>(pixelAmarillo[1]) << ", " << static_cast<int>(pixelAmarillo[2]) << '\n';

  Mat mascaraVerde;
  inRange(hsv, Scalar(55, 0, 0), Scalar(65, 255, 255), mascaraVerde);

  // La máscara decide dónde copiar el color original.
  Mat resultado = Mat::zeros(imagen.rows, imagen.cols, CV_8UC3);
  for (int i = 0; i < imagen.rows; i++) {
    for (int j = 0; j < imagen.cols; j++) {
      if (mascaraVerde.at<uchar>(i, j) == 255) {
        resultado.at<Vec3b>(i, j) = imagen.at<Vec3b>(i, j);
      }
    }
  }

  imshow("Imagen BGR", imagen);
  imshow("Mascara verde", mascaraVerde);
  imshow("Verde seleccionado", resultado);
  waitKey(0);
  return 0;
}
