#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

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

  cout << "Filas: " << imagen.rows << endl;
  cout << "Columnas: " << imagen.cols << endl;
  cout << "Canales: " << imagen.channels() << endl;

  // Cada índice representa un patrón, un grosor y un grupo.
  // Patrones: 0 columnas, 1 filas y 2 tablero. Grosores: 1 a 3.
  string nombres[3] = {"Columnas", "Filas", "Tablero"};
  long long sumas[3][4][2] = {};
  long long cantidades[3][4][2] = {};

  // Primer recorrido: calcular D una vez por píxel.
  for (int i = 0; i < imagen.rows; i++)
  {
    for (int j = 0; j < imagen.cols; j++)
    {
      Vec3b pixel = imagen.at<Vec3b>(i, j);
      int maximo = max({pixel[0], pixel[1], pixel[2]});
      int minimo = min({pixel[0], pixel[1], pixel[2]});
      int D = maximo - minimo;

      for (int grosor = 1; grosor <= 3; grosor++)
      {
        int grupos[3];
        grupos[0] = (j / grosor) % 2;
        grupos[1] = (i / grosor) % 2;
        grupos[2] = (i / grosor + j / grosor) % 2;

        for (int p = 0; p < 3; p++)
        {
          int grupo = grupos[p];
          sumas[p][grosor][grupo] += D;
          cantidades[p][grosor][grupo]++;
        }
      }
    }
  }

  // Comparar los promedios después de recorrer toda la imagen.
  int ganador = -1;
  int grosorGanador = 0;
  int grupoColor = 0;
  double mayorDiferencia = 0;
  bool empate = false;

  for (int p = 0; p < 3; p++)
  {
    for (int grosor = 1; grosor <= 3; grosor++)
    {
      if (cantidades[p][grosor][0] > 0 && cantidades[p][grosor][1] > 0)
      {
        double promedioPar = sumas[p][grosor][0] / static_cast<double>(cantidades[p][grosor][0]);
        double promedioImpar = sumas[p][grosor][1] / static_cast<double>(cantidades[p][grosor][1]);
        double diferencia = std::abs(promedioPar - promedioImpar);

        cout << nombres[p] << " | grosor " << grosor
             << " | pares: " << promedioPar << " | impares: " << promedioImpar
             << " | diferencia: " << diferencia << endl;

        if (diferencia > mayorDiferencia)
        {
          ganador = p;
          grosorGanador = grosor;
          mayorDiferencia = diferencia;
          empate = false;

          if (promedioPar > promedioImpar)
          {
            grupoColor = 0;
          }
          else
          {
            grupoColor = 1;
          }
        }
        else if (diferencia == mayorDiferencia)
        {
          empate = true;
        }
      }
    }
  }

  // Si hay un candidato, inspeccionar sus canales por separado.
  Mat paraAnalizar = imagen;
  if (ganador >= 0 && !empate)
  {
    cout << "Patron candidato: " << nombres[ganador] << endl;
    cout << "Grosor candidato: " << grosorGanador << endl;
    cout << "Grupo que se muestra en los canales: " << grupoColor << endl;

    int dimension = imagen.cols;
    if (ganador == 1)
    {
      dimension = imagen.rows;
    }

    int periodo = 2 * grosorGanador;
    int dimensionSalida = (dimension / periodo) * grosorGanador
                         + min(dimension % periodo, grosorGanador);
    int filasSalida = imagen.rows;
    int columnasSalida = imagen.cols;

    if (ganador == 1)
    {
      filasSalida = dimensionSalida;
    }
    else
    {
      columnasSalida = dimensionSalida;
    }

    paraAnalizar = Mat::zeros(filasSalida, columnasSalida, CV_8UC3);

    for (int i = 0; i < imagen.rows; i++)
    {
      for (int j = 0; j < imagen.cols; j++)
      {
        int bloqueColumna = j / grosorGanador;
        int bloqueFila = i / grosorGanador;
        int grupo = bloqueColumna % 2;
        int filaDestino = i;
        int columnaDestino = (bloqueColumna / 2) * grosorGanador + j % grosorGanador;

        if (ganador == 1)
        {
          grupo = bloqueFila % 2;
          filaDestino = (bloqueFila / 2) * grosorGanador + i % grosorGanador;
          columnaDestino = j;
        }
        else if (ganador == 2)
        {
          grupo = (bloqueFila + bloqueColumna) % 2;
        }

        if (grupo == grupoColor)
        {
          paraAnalizar.at<Vec3b>(filaDestino, columnaDestino) = imagen.at<Vec3b>(i, j);
        }
      }
    }
  }
  else
  {
    cout << "D no distingue un patron unico. Se muestran los canales del PNG original." << endl;
  }

  Mat canales[3];
  split(paraAnalizar, canales);

  imshow("Original", imagen);
  imshow("Canal azul", canales[0]);
  imshow("Canal verde", canales[1]);
  imshow("Canal rojo", canales[2]);
  waitKey(0);
  return 0;
}
