#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
  int opcion = 0;
  cout << "Elige una practica (1, 2 o 3): ";
  if (!(cin >> opcion) || opcion < 1 || opcion > 3)
  {
    cerr << "Opcion invalida.\n";
    return 1;
  }

  // Paso 1: construir la ruta, cargar la imagen a color y mostrar su tamaño.
  string ruta = "practica/practica/practica_" + to_string(opcion) + ".png";

  Mat imagen = imread(ruta, IMREAD_COLOR);

  if (imagen.empty())
  {
    cerr << "No se pudo cargar " << ruta << '\n';
    return 1;
  }

  cout << "Filas: " << imagen.rows << endl;
  cout << "Columnas: " << imagen.cols << endl;

  // Columnas pares e impares
  int sumasColumnas[2] = {0, 0};
  int cantidadesColumnas[2] = {0, 0};

  // Filas pares e impares
  int sumasFilas[2] = {0, 0};
  int cantidadesFilas[2] = {0, 0};

  // Tablero pares e impares
  int sumasTablero[2] = {0, 0};
  int cantidadesTablero[2] = {0, 0};

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {

      Vec3b pixel = imagen.at<Vec3b>(i, j);

      int maximo = max({pixel[0], pixel[1], pixel[2]});
      int minimo = min({pixel[0], pixel[1], pixel[2]});

      int D = maximo - minimo;

      // Como el indice para pares es 0 y para impares 1
      //  Tomo ese resultado y le uso de mejor manera para
      //  hacer el promedio de las columnas, filas y tablero
      int grupoColumna = j % 2; // 0 para pares, 1 para impares
      sumasColumnas[grupoColumna] = sumasColumnas[grupoColumna] + D;
      cantidadesColumnas[grupoColumna]++;

      int grupoFilas = i % 2; // 0 para pares, 1 para impares
      sumasFilas[grupoFilas] = sumasFilas[grupoFilas] + D;
      cantidadesFilas[grupoFilas]++;

      int grupoTablero = (i + j) % 2; // 0 para pares, 1 para impares
      sumasTablero[grupoTablero] = sumasTablero[grupoTablero] + D;
      cantidadesTablero[grupoTablero]++;
    }
  }

  double promedioColumnasPares = sumasColumnas[0] / static_cast<double>(cantidadesColumnas[0]);
  double promedioColumnasImpares = sumasColumnas[1] / static_cast<double>(cantidadesColumnas[1]);
  double promedioFilasPares = sumasFilas[0] / static_cast<double>(cantidadesFilas[0]);
  double promedioFilasImpares = sumasFilas[1] / static_cast<double>(cantidadesFilas[1]);
  double promedioTableroPares = sumasTablero[0] / static_cast<double>(cantidadesTablero[0]);
  double promedioTableroImpares = sumasTablero[1] / static_cast<double>(cantidadesTablero[1]);

  double diferencias[3] = {0, 0, 0};
  diferencias[0] = abs(promedioColumnasPares - promedioColumnasImpares); // columnas
  diferencias[1] = abs(promedioFilasPares - promedioFilasImpares);       // filas
  diferencias[2] = abs(promedioTableroPares - promedioTableroImpares);   // tablero

  cout << "Diferencia Columnas: " << diferencias[0] << endl;
  cout << "Diferencia Filas: " << diferencias[1] << endl;
  cout << "Diferencia Tablero: " << diferencias[2] << endl;

  int ganador = 0;
  String patron = "";
  int filasSalida = imagen.rows;
  int columnasSalida = imagen.cols;

  for (int p = 1; p < 3; p++)
  {
    if (diferencias[p] > diferencias[ganador])
    {

      ganador = p;
    }
  }

  // En el caso de filas
  if (ganador == 1)
  {

    filasSalida = filasSalida / 2;
  }
  else
  { // En el caso de columnas o tablero

    columnasSalida = columnasSalida / 2;
  }

  cout << "Filas Salida: " << filasSalida << endl;
  cout << "Columnas Salida: " << columnasSalida << endl;

  Mat palabra = Mat::zeros(filasSalida, columnasSalida, CV_8UC1);
  Mat numero = Mat::zeros(filasSalida, columnasSalida, CV_8UC1);

  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);

      int grupo = j % 2; // 0 para pares, 1 para impares
      int filaDestino = i;
      int columnaDestino = j / 2;

      patron = "Columnas";

      if (ganador == 1)
      {
        grupo = i % 2; // 0 para pares, 1 para impares
        filaDestino = i / 2;
        columnaDestino = j;

        patron = "Filas";
      }
      else if (ganador == 2)
      {
        grupo = (i + j) % 2;

        patron = "Tablero";
      }
      if (grupo == 0)
      {

        palabra.at<uchar>(filaDestino, columnaDestino) = pixel[0];
      }
      else
      {
        numero.at<uchar>(filaDestino, columnaDestino) = pixel[2];
      }
    }
  }

  Mat palabraSuavizada;
  Mat palabraBinaria;
  Mat numeroSuavizado;
  Mat numeroBinario;

  cout << "El patron es de " << patron << endl;

  // Para la palabra
  GaussianBlur(palabra, palabraSuavizada, Size(5, 5), 1.73, 1.73);
  inRange(palabraSuavizada, Scalar(120), Scalar(255), palabraBinaria);

  // Para el numero
  medianBlur(numero, numeroSuavizado, 5);
  inRange(numeroSuavizado, Scalar(0), Scalar(108), numeroBinario);

  imshow("Palabra", palabra);
  imshow("Palabra Suavizada", palabraSuavizada);
  imshow("Palabra Binaria", palabraBinaria);
  imshow("Numero Suavizado", numeroSuavizado);
  imshow("Numero Binario", numeroBinario);

  waitKey(0);
  //A gris 0,114B + 0,587G + 0,299R
  return 0;
} 
