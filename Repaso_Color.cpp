#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
  Mat imagen(160, 320, CV_8UC3);
  const Vec3b verde(0, 255, 0);
  const Vec3b amarillo(0, 255, 255);

  // Crear dos zonas en BGR con el mismo recorrido que en el simulacro.
  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      if (j < imagen.cols / 2)
      {
        imagen.at<Vec3b>(i, j) = verde;
      }
      else
      {
        imagen.at<Vec3b>(i, j) = amarillo;
      }
    }
  }

  // Paso 1. Convertir a HSV y comparar un píxel de cada zona.
  Mat hsv;
  Mat mascaraVerde;
  cvtColor(imagen, hsv, COLOR_BGR2HSV);

  Vec3b pixel1 = hsv.at<Vec3b>(0, 0);
  Vec3b pixel2 = hsv.at<Vec3b>(0, 319);

  cout << "Pixel 1 [H]: " << static_cast<int>(pixel1[0]) << endl;
  cout << "Pixel 1 [S]: " << static_cast<int>(pixel1[1]) << endl;
  cout << "Pixel 1 [V]: " << static_cast<int>(pixel1[2]) << endl;

  cout << "Pixel 2 [H]: " << static_cast<int>(pixel2[0]) << endl;
  cout << "Pixel 2 [S]: " << static_cast<int>(pixel2[1]) << endl;
  cout << "Pixel 2 [V]: " << static_cast<int>(pixel2[2]) << endl;

  inRange(hsv, Scalar(55, 0, 0), Scalar(65, 255, 255), mascaraVerde);

  Mat resultado = Mat::zeros(imagen.rows, imagen.cols, CV_8UC3);

  for (int i = 0; i < mascaraVerde.rows; i++)
  {
    for (int j = 0; j < mascaraVerde.cols; j++)
    {
      if (mascaraVerde.at<uchar>(i, j) == 255)
      {
        resultado.at<Vec3b>(i, j) = imagen.at<Vec3b>(i, j);
      }
    }
  }

  imshow("Imagen BGR", imagen);
  imshow("Imagen HSV", hsv);
  imshow("Mascara Verde", mascaraVerde);
  imshow("Resultado", resultado);

  Mat grisPromedio = Mat::zeros(imagen.rows, imagen.cols, CV_8UC1);

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);

      double promedio = (pixel[0] + pixel[1] + pixel[2]) / 3;

      grisPromedio.at<uchar>(i, j) = promedio;
    }
  }

  
  int histograma[256] = {0};

  for (int i = 0; i < grisPromedio.rows; i++)
  {
    for (int j = 0; j < grisPromedio.cols; j++)
    {
      histograma[static_cast<int>(grisPromedio.at<uchar>(i, j))]++;
    }
  }

  Mat grisEcualizado = Mat::zeros(imagen.rows, imagen.cols, CV_8UC1);

  equalizeHist(grisPromedio, grisEcualizado);

  imshow("Imagen Gris Promedio", grisPromedio);
  imshow("Imagen Gris Ecualizado", grisEcualizado);

  cout << "Pixel 0" << grisEcualizado.at<uchar>(0, 0) << endl;
  cout << "Pixel 319" << grisEcualizado.at<uchar>(0, 319) << endl;



  cout << "histograma[85]: " << histograma[85] << endl;
  cout << "histograma[170]: " << histograma[170] << endl;

  cout << "Pixel izquierda" << static_cast<int>(grisPromedio.at<uchar>(0, 0)) << endl;
  cout << "Pixel derecha" << static_cast<int>(grisPromedio.at<uchar>(0, 319)) << endl;

  Mat grisPonderado = Mat::zeros(imagen.rows, imagen.cols, CV_8UC1);

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);

      double ponderado = 0.114 * pixel[0] + 0.587 * pixel[1] + 0.299 * pixel[2];

      grisPonderado.at<uchar>(i, j) = ponderado;
    }
  }

  cout << "Pixel izquierda" << static_cast<int>(grisPonderado.at<uchar>(0, 0)) << endl;
  cout << "Pixel derecha" << static_cast<int>(grisPonderado.at<uchar>(0, 319)) << endl;

  waitKey(0);
  return 0;
}
