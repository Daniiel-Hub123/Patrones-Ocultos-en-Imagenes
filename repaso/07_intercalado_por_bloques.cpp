#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

#define GROSOR_MAXIMO 3
#define CANTIDAD_PATRONES 4

using namespace std;
using namespace cv;

int main()
{
  int opcion = 0;
  cout << "Elige una practica (1, 2 o 3), o 4 para cargar otro PNG: ";
  if (!(cin >> opcion) || opcion < 1 || opcion > 4)
  {
    cerr << "Opcion invalida." << endl;
    return 1;
  }

  string ruta;
  if (opcion == 4)
  {
    cout << "Ruta del PNG: ";
    getline(cin >> ws, ruta);
  }
  else
  {
    ruta = "practica/practica/practica_" + to_string(opcion) + ".png";
  }

  Mat imagen = imread(ruta, IMREAD_COLOR);
  if (imagen.empty())
  {
    cerr << "No se pudo cargar " << ruta << endl;
    return 1;
  }

  int columnas = 0;
  int filas = 1;
  int tablero = 2;
  int diagonales = 3;
  string nombres[CANTIDAD_PATRONES] = {"Columnas", "Filas", "Tablero", "Diagonales"};

  // Los índices indican patrón, grosor y grupo. El grosor 1 usa la posición 1.
  long long sumas[CANTIDAD_PATRONES][GROSOR_MAXIMO + 1][2] = {};
  long long cantidades[CANTIDAD_PATRONES][GROSOR_MAXIMO + 1][2] = {};

  // Primer recorrido: medir D y acumular evidencia para cada hipótesis.
  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);
      int maximo = max({pixel[0], pixel[1], pixel[2]});
      int minimo = min({pixel[0], pixel[1], pixel[2]});
      int D = maximo - minimo;

      for (int grosor = 1; grosor <= GROSOR_MAXIMO; grosor++)
      {
        int bloqueFila = i / grosor;
        int bloqueColumna = j / grosor;
        int grupos[CANTIDAD_PATRONES];
        grupos[columnas] = bloqueColumna % 2;
        grupos[filas] = bloqueFila % 2;
        grupos[tablero] = (bloqueFila + bloqueColumna) % 2;
        grupos[diagonales] = ((i + j) / grosor) % 2;

        for (int p = 0; p < CANTIDAD_PATRONES; p++)
        {
          int grupo = grupos[p];
          sumas[p][grosor][grupo] += D;
          cantidades[p][grosor][grupo]++;
        }
      }
    }
  }

  int ganador = -1;
  int grosorGanador = 0;
  int grupoPalabra = 0;
  double mayorDiferencia = 0;
  bool empate = false;

  for (int p = 0; p < CANTIDAD_PATRONES; p++)
  {
    for (int grosor = 1; grosor <= GROSOR_MAXIMO; grosor++)
    {
      // Con grosor 1, diagonales y tablero representan la misma separación.
      if ((p == diagonales && grosor == 1) ||
          cantidades[p][grosor][0] == 0 || cantidades[p][grosor][1] == 0)
      {
        continue;
      }

      double promedioPar = sumas[p][grosor][0] / static_cast<double>(cantidades[p][grosor][0]);
      double promedioImpar = sumas[p][grosor][1] / static_cast<double>(cantidades[p][grosor][1]);
      double diferencia = std::abs(promedioPar - promedioImpar);
      cout << nombres[p] << " de grosor " << grosor
           << " | pares: " << promedioPar << " | impares: " << promedioImpar
           << " | diferencia: " << diferencia << endl;

      if (diferencia > mayorDiferencia)
      {
        mayorDiferencia = diferencia;
        ganador = p;
        grosorGanador = grosor;
        grupoPalabra = 0;
        if (promedioImpar < promedioPar)
        {
          grupoPalabra = 1;
        }
        empate = false;
      }
      else if (diferencia == mayorDiferencia)
      {
        empate = true;
      }
    }
  }

  if (ganador == -1 || empate)
  {
    cerr << "Las diferencias de D no identifican un patron unico." << endl;
    return 1;
  }

  cout << "Patron: " << nombres[ganador] << endl;
  cout << "Grosor: " << grosorGanador << endl;

  int filasSalida = imagen.rows;
  int columnasSalida = imagen.cols;
  int dimension = imagen.cols;
  if (ganador == filas)
  {
    dimension = imagen.rows;
  }

  // Cada par de bloques aporta un bloque a cada salida.
  int periodo = 2 * grosorGanador;
  int dimensionSalida = (dimension / periodo) * grosorGanador
                       + min(dimension % periodo, grosorGanador);
  if (ganador == filas)
  {
    filasSalida = dimensionSalida;
  }
  else
  {
    columnasSalida = dimensionSalida;
  }

  cout << "Filas salida: " << filasSalida << endl;
  cout << "Columnas salida: " << columnasSalida << endl;
  Mat palabra = Mat::zeros(filasSalida, columnasSalida, CV_8UC1);
  // El relleno de un bloque incompleto queda fuera del rango de los dígitos.
  Mat numero(filasSalida, columnasSalida, CV_8UC1, Scalar(255));

  // Segundo recorrido: compactar solo los dos grupos del patrón ganador.
  for (int i = 0; i < imagen.rows; i++)
  {
    int columnasUsadas[2] = {0, 0};
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);
      int bloqueColumna = j / grosorGanador;
      int bloqueFila = i / grosorGanador;
      int grupo = bloqueColumna % 2;
      int filaDestino = i;
      int columnaDestino = (bloqueColumna / 2) * grosorGanador + j % grosorGanador;

      if (ganador == filas)
      {
        grupo = bloqueFila % 2;
        filaDestino = (bloqueFila / 2) * grosorGanador + i % grosorGanador;
        columnaDestino = j;
      }
      else if (ganador == tablero)
      {
        grupo = (bloqueFila + bloqueColumna) % 2;
      }
      else if (ganador == diagonales)
      {
        // La primera franja puede comenzar a mitad de un bloque en esta fila.
        grupo = ((i + j) / grosorGanador) % 2;
        columnaDestino = columnasUsadas[grupo];
        columnasUsadas[grupo]++;
      }

      if (grupo == grupoPalabra)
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

  // Los rangos son los de Principal_PasoAPaso.cpp para los PNG del simulacro.
  GaussianBlur(palabra, palabraSuavizada, Size(5, 5), 1.73, 1.73);
  inRange(palabraSuavizada, Scalar(120), Scalar(255), palabraBinaria);
  medianBlur(numero, numeroSuavizado, 5);
  inRange(numeroSuavizado, Scalar(0), Scalar(108), numeroBinario);

  imshow("Palabra", palabra);
  imshow("Numero rojo", numero);
  imshow("Palabra binaria", palabraBinaria);
  imshow("Numero binario", numeroBinario);
  waitKey(0);
  return 0;
}
