#include <cmath>
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
  Mat foto = imread("foto.jpg", IMREAD_GRAYSCALE);
  if (foto.empty())
  {
    cerr << "No se pudo cargar foto.jpg. Ejecuta desde la carpeta Repaso Prueba U2.\n";
    return 1;
  }

  Mat suavizada;
  GaussianBlur(foto, suavizada, Size(5, 5), 1.73, 1.73);

  Mat gX;

  // Tu turno. Calcula Sobel en X y prepara una imagen para visualizarlo.
  Sobel(suavizada, gX, CV_16S, 1, 0, 3); // el 3 es el tamaño del kernel

  Mat gXVisible;

  convertScaleAbs(gX, gXVisible);

  Mat gY;

  Sobel(suavizada, gY, CV_16S, 0, 1, 3); // el 3 es el tamaño del kernel

  Mat gYVisible;

  convertScaleAbs(gY, gYVisible);

  Mat magnitud(gX.rows, gX.cols, CV_32FC1);
  Mat direccion(gX.rows, gX.cols, CV_32FC1);

  for (int i = 0; i < gX.rows; i++)
  {
    for (int j = 0; j < gX.cols; j++)
    {
      float gx = gX.at<short>(i, j);
      float gy = gY.at<short>(i, j);

      magnitud.at<float>(i, j) = std::sqrt(gx * gx + gy * gy);
      direccion.at<float>(i, j) = std::atan2(gy, gx) * 180.0 / CV_PI;
    }
  }

  /*
  Mat magnitudVisible;
  convertScaleAbs(magnitud, magnitudVisible);
  imshow("Magnitud del gradiente", magnitudVisible);
  -------------------------------------------------------------------
  Mat gX, gY, magnitud;

  Sobel(suavizada, gX, CV_32F, 1, 0, 3);
  Sobel(suavizada, gY, CV_32F, 0, 1, 3);
  cv::magnitude(gX, gY, magnitud);

  */

  Mat bordes;

  addWeighted(gXVisible, 0.5, gYVisible, 0.5, 0, bordes);

  

  imshow("Foto gris", foto);
  imshow("Foto suavizada", suavizada);
  imshow("Sobel X", gXVisible);
  imshow("Sobel Y", gYVisible);
  imshow("Bordes", bordes);

  waitKey(0);
  return 0;
}
