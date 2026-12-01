#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main() {
  // Los dos niveles que obtuvimos con el gris por promedio.
  Mat gris(160, 320, CV_8UC1);
  for (int i = 0; i < gris.rows; i++) {
    for (int j = 0; j < gris.cols; j++) {
      if (j < gris.cols / 2) {
        gris.at<uchar>(i, j) = 85;
      } else {
        gris.at<uchar>(i, j) = 170;
      }
    }
  }

  Mat ecualizada;
  equalizeHist(gris, ecualizada);

  const int derecha = gris.cols - 1;
  cout << "Antes (izquierda, derecha): "
       << static_cast<int>(gris.at<uchar>(0, 0)) << ", "
       << static_cast<int>(gris.at<uchar>(0, derecha)) << '\n';
  cout << "Despues (izquierda, derecha): "
       << static_cast<int>(ecualizada.at<uchar>(0, 0)) << ", "
       << static_cast<int>(ecualizada.at<uchar>(0, derecha)) << '\n';

  imshow("Gris original", gris);
  imshow("Ecualizacion global", ecualizada);
  waitKey(0);
  return 0;
}
