#include "opencv2/core/hal/interface.h"
#include "opencv2/core/matx.hpp"
#include "opencv2/core/types.hpp"
#include "opencv2/highgui.hpp"
#include <iostream>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main(int argc, char *argv[])
{

  int opcion = 0;

  cout << "Elija una imagen (1,2 o 3): ";
  cin >> opcion;

  Mat imagen;
  // 1. Cargar la imagen a color
  if (opcion < 1 || opcion > 3)
  {

    cout << "Opción inválida. Por favor, elija 1, 2 o 3." << endl;
    return 1;
  }
  else
  {

    if (opcion == 1)
    {

      imagen = imread("practica/practica/practica_1.png");
      cout << "Imagen 1 seleccionada." << endl;
    }
    else if (opcion == 2)
    {

      imagen = imread("practica/practica/practica_2.png");
      cout << "Imagen 2 seleccionada." << endl;
    }
    else if (opcion == 3)
    {

      imagen = imread("practica/practica/practica_3.png");
      cout << "Imagen 3 seleccionada." << endl;
    }
  }

  // 2. Comprobar que se cargó
  if (imagen.empty())
  {
    cout << "No se pudo cargar la imagen" << endl;
    return 1;
  }

  cout << " Tamaño de la imagen: " << imagen.size() << endl;

  // Leer el píxel de la primera fila y primera columna
  Vec3b pixel = imagen.at<Vec3b>(0, 0);

  // Mostrar sus componentes BGR
  cout << "Azul: " << (int)pixel[0] << endl;
  cout << "Verde: " << (int)pixel[1] << endl;
  cout << "Rojo: " << (int)pixel[2] << endl;
  // 3. Convertir a escala de grises
  Mat imagenGris = Mat::zeros(Size(imagen.cols, imagen.rows), CV_8UC1);

  // 3. Consultar sus características
  cout << "Ancho: " << imagen.cols << endl;
  cout << "Alto: " << imagen.rows << endl;
  cout << "Canales: " << imagen.channels() << endl;

  // imagen.at<Vec3b>(0, 0) = Vec3b(0, 0, 0);

  pixel = imagen.at<Vec3b>(0, 0);

  int primerPixel = (pixel[0] + pixel[1] + pixel[2]) / 3;

  cout << "Primer pixel en gris: " << primerPixel << endl;

  cout << "Azul: " << (int)pixel[0] << endl;
  cout << "Verde: " << (int)pixel[1] << endl;
  cout << "Rojo: " << (int)pixel[2] << endl;

  // Para columnas
  int sumaPares = 0;
  int cantidadPares = 0;
  int sumaImpares = 0;
  int cantidadImpares = 0;

  // Para filas
  int sumaParesFilas = 0;
  int cantidadParesFilas = 0;
  int sumaImparesFilas = 0;
  int cantidadImparesFilas = 0;

  // Matriz con las mismas filas y la mitad de las columnas de la imagen original
  Mat imagenPares = Mat::zeros(imagen.rows, imagen.cols / 2, CV_8UC1);
  Mat imagenImpares = Mat::zeros(imagen.rows, imagen.cols / 2, CV_8UC3);

  // Para el caso de la imagen practica 2, donde las columas pares e impares
  // tienen promedios muy parecidas, ahora sería para evalular las filas para
  //  distinguir la palabra y numero
  Mat imagenParesFilas = Mat::zeros(imagen.rows / 2, imagen.cols, CV_8UC1);
  Mat imagenImparesFilas = Mat::zeros(imagen.rows / 2, imagen.cols, CV_8UC3);

  // Sumas y contadores nuevos para la nueva hipotesis tablero
  int sumaParesTablero = 0;
  int sumaImparesTablero = 0;
  int contParesTablero = 0;
  int contImparesTablero = 0;

  Mat imagenParesTablero = Mat::zeros(imagen.rows, imagen.cols / 2, CV_8UC1);
  Mat imagenImparesTablero = Mat::zeros(imagen.rows, imagen.cols / 2, CV_8UC3);

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {

      Vec3b color = imagen.at<Vec3b>(i, j);

      // Determinar el valor maximo y minimo de los canales de color del píxel
      int minimo = color[0];
      int maximo = color[0];

      // Verde [1]
      if (color[1] < minimo)
      {
        minimo = color[1];
      }

      if (color[1] > maximo)
      {
        maximo = color[1];
      }

      // Rojo [2]
      if (color[2] < minimo)
      {
        minimo = color[2];
      }

      if (color[2] > maximo)
      {
        maximo = color[2];
      }

      // Diferencia entre el valor máximo y mínimo de los canales de color del píxel
      int D = maximo - minimo;

      if ((i + j) % 2 == 0)
      {

        imagenParesTablero.at<uchar>(i, j / 2) = color[0];

        sumaParesTablero = sumaParesTablero + D;
        contParesTablero++;
      }
      else
      {

        imagenImparesTablero.at<Vec3b>(i, j / 2) = color;

        sumaImparesTablero = sumaImparesTablero + D;
        contImparesTablero++;
      }

      // Promedio calculado para las columas con j
      if (j % 2 == 0)
      {

        // Asignar el nuevo pixel en la imagenPares
        imagenPares.at<uchar>(i, j / 2) = color[0];

        sumaPares = sumaPares + D;
        cantidadPares++;
      }
      else
      {

        // Asignar el nuevo pixel con el color completo, es decir, con los tres canales de color, en la imagenImpares
        imagenImpares.at<Vec3b>(i, j / 2) = color;

        sumaImpares = sumaImpares + D;
        cantidadImpares++;
      }

      // Promedio calculado para las filas con i
      if (i % 2 == 0)
      {

        imagenParesFilas.at<uchar>(i / 2, j) = color[0];

        sumaParesFilas = sumaParesFilas + D;
        cantidadParesFilas++;
      }
      else
      {

        imagenImparesFilas.at<Vec3b>(i / 2, j) = color;

        sumaImparesFilas = sumaImparesFilas + D;
        cantidadImparesFilas++;
      }
    }
  }

  // Bloque de calculos en variables
  double promedioColumnasPares = static_cast<double>(sumaPares) / cantidadPares;
  double promedioColumnasImpares = static_cast<double>(sumaImpares) / cantidadImpares;
  double promedioFilasPares = static_cast<double>(sumaParesFilas) / cantidadParesFilas;
  double promedioFilasImpares = static_cast<double>(sumaImparesFilas) / cantidadImparesFilas;
  double promedioTableroPares = static_cast<double>(sumaParesTablero) / contParesTablero;
  double promedioTableroImpares = static_cast<double>(sumaImparesTablero) / contImparesTablero;

  // Bloque de calculos para decisión de la hipótesis
  double difColumnas = abs(promedioColumnasPares - promedioColumnasImpares);
  double difFilas = abs(promedioFilasPares - promedioFilasImpares);
  double difTablero = abs(promedioTableroPares - promedioTableroImpares);

  String patron = "";

  int filasSalida = imagen.rows;
  int columnasSalida = imagen.cols;

  // Elegir el patrón
  if (difColumnas > difFilas && difColumnas > difTablero)
  {

    patron = "Columnas";
    columnasSalida = columnasSalida / 2;
    cout << "El patron es de columnas" << endl;
  }
  else if (difFilas > difColumnas && difFilas > difTablero)
  {

    patron = "Filas";
    filasSalida = filasSalida / 2;
    cout << "El patron es de filas" << endl;
  }
  else
  {

    patron = "Tablero";
    columnasSalida = columnasSalida / 2;
    cout << "El patron es de tablero" << endl;
  }

  Mat imagenPalabra = Mat::zeros(filasSalida, columnasSalida, CV_8UC1);
  Mat imagenNumero = Mat::zeros(filasSalida, columnasSalida, CV_8UC3);

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {

      Vec3b color = imagen.at<Vec3b>(i, j);

      if (patron == "Columnas")
      {

        if (j % 2 == 0)
        {

          // Asignar el nuevo pixel en la imagenPares
          imagenPalabra.at<uchar>(i, j / 2) = color[0];
        }
        else
        {

          // Asignar el nuevo pixel con el color completo, es decir, con los tres canales de color, en la imagenImpares
          imagenNumero.at<Vec3b>(i, j / 2) = color;
        }
      }
      else if (patron == "Filas")
      {

        if (i % 2 == 0)
        {

          imagenPalabra.at<uchar>(i / 2, j) = color[0];
        }
        else
        {

          imagenNumero.at<Vec3b>(i / 2, j) = color;
        }
      }
      else if (patron == "Tablero")
      {

        if ((i + j) % 2 == 0)
        {

          imagenPalabra.at<uchar>(i, j / 2) = color[0];
        }
        else
        {

          imagenNumero.at<Vec3b>(i, j / 2) = color;
        }
      }
    }
  }

  // BLOQUE DE FILTROS

  //----------------------------------------------------------------------------------------

  Mat canales[3];

  split(imagenNumero, canales);

  Mat imagenRojo = Mat::zeros(Size(canales[2].cols, canales[2].rows), CV_8UC1);

  medianBlur(canales[2], imagenRojo, 3);

  Mat imagenRojoRealzada = Mat::zeros(Size(canales[2].cols, canales[2].rows), CV_8UC1);

  equalizeHist(imagenRojo, imagenRojoRealzada);

  //----------------------------------------------------------------------------------------

  Mat imagenPalabraSuavizada = Mat::zeros(Size(imagenPalabra.cols, imagenPalabra.rows), CV_8UC1);

  medianBlur(imagenPalabra, imagenPalabraSuavizada, 3);

  Mat imagenPalabraRealzada = Mat::zeros(Size(imagenPalabra.cols, imagenPalabra.rows), CV_8UC1);

  equalizeHist(imagenPalabraSuavizada, imagenPalabraRealzada);

  //----------------------------------------------------------------------------------------

  cout << "Suma de D en Pares: " << sumaPares << endl;
  cout << "Suma de D en Impares: " << sumaImpares << endl;
  cout << "Pixeles totales par e impar:  " << imagen.total() / 2 << endl;
  cout << "Promedio de diferencias de píxeles en columnas pares: " << promedioColumnasPares << endl;
  cout << "Promedio de diferencias de píxeles en columnas impares: " << promedioColumnasImpares << endl;
  cout << "Promedio de diferencias de píxeles en filas pares: " << promedioFilasPares << endl;
  cout << "Promedio de diferencias de píxeles en filas impares: " << promedioFilasImpares << endl;
  cout << "Promedio de diferencias de píxeles en tablero pares: " << promedioTableroPares << endl;
  cout << "Promedio de diferencias de píxeles en tablero impares: " << promedioTableroImpares << endl;

  // 4. Crear una ventana y mostrar la imagen
  // namedWindow("ImagenPalabra", WINDOW_FREERATIO);
  namedWindow("ImagenPalabraRealzada", WINDOW_FREERATIO);
  namedWindow("ImagenRojoRealzada", WINDOW_FREERATIO);
  // namedWindow("ImagenNumero", WINDOW_FREERATIO);
  // imshow("ImagenPalabra", imagenPalabra);
  imshow("ImagenPalabraRealzada", imagenPalabraRealzada);
  imshow("ImagenRojoRealzada", imagenRojoRealzada);

  // namedWindow("Imagen", WINDOW_FREERATIO);
  // namedWindow("Imagen Pares", WINDOW_FREERATIO);
  // namedWindow("Imagen Pares Realzada Tablero", WINDOW_FREERATIO);
  // namedWindow("Imagen Impares", WINDOW_FREERATIO);
  // namedWindow("Canal Azul", WINDOW_FREERATIO);
  // namedWindow("Canal Verde", WINDOW_FREERATIO);
  // namedWindow("Canal Rojo", WINDOW_FREERATIO);
  // namedWindow("Imagen Rojo", WINDOW_FREERATIO);
  // namedWindow("Imagen Rojo Realzada", WINDOW_FREERATIO);
  // namedWindow("Imagen Tablero Pares", WINDOW_FREERATIO);
  // imshow("Imagen", imagen);
  // imshow("Imagen Pares", imagenPares);
  // imshow("Imagen Pares Realzada Tablero", imagenParesRealzadaTab);
  // imshow("Imagen Impares", imagenImpares);
  // imshow("Canal Azul", canales[0]);
  // imshow("Canal Verde", canales[1]);
  // imshow("Canal Rojo", canales[2]);
  // imshow("Imagen Rojo", imagenRojo);
  // imshow("Imagen Rojo Realzada", imagenRojoRealzada);
  // imshow("Imagen Tablero Pares", imagenParesTablero);

  // 5. Esperar una tecla y cerrar las ventanas
  waitKey(0);
  destroyAllWindows();

  return 0;
}
