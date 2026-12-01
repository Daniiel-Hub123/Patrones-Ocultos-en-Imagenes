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

  // Cada intensidad es el índice de su propio contador.
  int histograma[256] = {0};
  for (int i = 0; i < gris.rows; i++) {
    for (int j = 0; j < gris.cols; j++) {
      const int intensidad = gris.at<uchar>(i, j);
      histograma[intensidad]++;
    }
  }

  cout << "histograma[85]: " << histograma[85] << '\n';
  cout << "histograma[170]: " << histograma[170] << '\n';
  imshow("Imagen del histograma", gris);
  waitKey(0);
  return 0;
}
