#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
  // Cambia estos valores para probar otra imagen con este mismo patrón.
  string ruta = "practica/practica/practica_3.png";
  int grosor = 1;
  int canalNumero = 2; // BGR: azul 0, verde 1, rojo 2.

  Mat imagen = imread(ruta, IMREAD_COLOR);
  if (imagen.empty() || grosor < 1 || canalNumero < 0 || canalNumero > 2)
  {
    cerr << "Revisa la ruta del PNG, el grosor y el canal." << endl;
    return 1;
  }

  // Primer recorrido: comparar D en los dos grupos de tablero.
  long long sumas[2] = {0, 0};
  long long cantidades[2] = {0, 0};

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);
      int maximo = max({pixel[0], pixel[1], pixel[2]});
      int minimo = min({pixel[0], pixel[1], pixel[2]});
      int D = maximo - minimo;

      int grupo = (i / grosor + j / grosor) % 2;
      sumas[grupo] += D;
      cantidades[grupo]++;
    }
  }

  if (cantidades[0] == 0 || cantidades[1] == 0)
  {
    cerr << "Este grosor deja uno de los grupos vacio." << endl;
    return 1;
  }

  double promedioPar = sumas[0] / static_cast<double>(cantidades[0]);
  double promedioImpar = sumas[1] / static_cast<double>(cantidades[1]);
  cout << "Patron que se prueba: tablero" << endl;
  cout << "Grosor: " << grosor << endl;
  cout << "D promedio par: " << promedioPar << endl;
  cout << "D promedio impar: " << promedioImpar << endl;
  cout << "Diferencia: " << std::abs(promedioPar - promedioImpar) << endl;

  int grupoPalabra = 0;
  if (promedioImpar < promedioPar)
  {
    grupoPalabra = 1;
  }

  // Calcular el espacio para los bloques completos y el último parcial.
  int filasSalida = imagen.rows;
  int columnasSalida = imagen.cols;
  int periodo = grosor * 2;
  int dimension = imagen.cols;
  columnasSalida = (dimension / periodo) * grosor + min(dimension % periodo, grosor);

  Mat palabra = Mat::zeros(filasSalida, columnasSalida, CV_8UC1);
  Mat numero(filasSalida, columnasSalida, CV_8UC1, Scalar(255));

  // Segundo recorrido: copiar cada píxel a su posición de destino.
  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);
      int bloqueFila = i / grosor;
      int bloqueColumna = j / grosor;
      int grupo = (bloqueFila + bloqueColumna) % 2;
      int filaDestino = i;
      int columnaDestino = (bloqueColumna / 2) * grosor + j % grosor;

      if (grupo == grupoPalabra)
      {
        palabra.at<uchar>(filaDestino, columnaDestino) = pixel[0];
      }
      else
      {
        numero.at<uchar>(filaDestino, columnaDestino) = pixel[canalNumero];
      }
    }
  }

  // Realce del simulacro. Para otro PNG, mide sus intensidades antes de cambiar los rangos.
  Mat palabraSuavizada;
  Mat palabraBinaria;
  GaussianBlur(palabra, palabraSuavizada, Size(5, 5), 1.73, 1.73);
  inRange(palabraSuavizada, Scalar(120), Scalar(255), palabraBinaria);

  Mat numeroSuavizado;
  Mat numeroBinario;
  medianBlur(numero, numeroSuavizado, 5);
  inRange(numeroSuavizado, Scalar(0), Scalar(108), numeroBinario);

  imshow("Palabra", palabra);
  imshow("Numero", numero);
  imshow("Palabra binaria", palabraBinaria);
  imshow("Numero binario", numeroBinario);
  waitKey(0);
  return 0;
}
