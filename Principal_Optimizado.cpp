#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

enum Patron { Columnas, Filas, Tablero };

int main() {
  int opcion = 0;
  cout << "Elige una practica (1, 2 o 3): ";
  if (!(cin >> opcion) || opcion < 1 || opcion > 3) {
    cerr << "Opcion invalida.\n";
    return 1;
  }

  const string ruta = "practica/practica/practica_" + to_string(opcion) + ".png";
  const Mat imagen = imread(ruta, IMREAD_COLOR);
  if (imagen.empty()) {
    cerr << "No se pudo cargar " << ruta << '\n';
    return 1;
  }
  if (imagen.rows < 2 || imagen.cols < 2) {
    cerr << "La imagen necesita al menos dos filas y dos columnas.\n";
    return 1;
  }

  // Cada patrón tiene una suma de D y un contador para cada grupo.
  const array<const char*, 3> nombres = {"Columnas", "Filas", "Tablero"};
  array<array<long long, 2>, 3> sumas{};
  array<array<int, 2>, 3> cantidades{};

  for (int i = 0; i < imagen.rows; ++i) {
    for (int j = 0; j < imagen.cols; ++j) {
      const Vec3b color = imagen.at<Vec3b>(i, j);
      const int diferencia = max({color[0], color[1], color[2]})
                           - min({color[0], color[1], color[2]});
      const array<int, 3> grupos = {j % 2, i % 2, (i + j) % 2};

      for (int p = 0; p < 3; ++p) {
        sumas[p][grupos[p]] += diferencia;
        ++cantidades[p][grupos[p]];
      }
    }
  }

  int patron = Columnas;
  int grupoPalabra = 0;
  double mayorDiferencia = -1.0;
  bool empate = false;
  for (int p = 0; p < 3; ++p) {
    const double mediaPar = static_cast<double>(sumas[p][0]) / cantidades[p][0];
    const double mediaImpar = static_cast<double>(sumas[p][1]) / cantidades[p][1];
    const double diferencia = std::abs(mediaPar - mediaImpar);

    cout << nombres[p] << " | pares: " << mediaPar
         << " | impares: " << mediaImpar << " | diferencia: " << diferencia << '\n';
    if (diferencia > mayorDiferencia) {
      mayorDiferencia = diferencia;
      patron = p;
      grupoPalabra = mediaPar < mediaImpar ? 0 : 1;
      empate = false;
    } else if (diferencia == mayorDiferencia) {
      empate = true;
    }
  }

  if (empate) {
    cerr << "Los promedios no permiten elegir un patron unico.\n";
    return 1;
  }
  cout << "Patron detectado: " << nombres[patron] << '\n';

  const bool porFilas = patron == Filas;
  if ((porFilas ? imagen.rows : imagen.cols) % 2 != 0) {
    cerr << "La dimension que se va a dividir debe ser par.\n";
    return 1;
  }

  // Se reservan únicamente las dos salidas del patrón ganador.
  const int filasSalida = porFilas ? imagen.rows / 2 : imagen.rows;
  const int columnasSalida = porFilas ? imagen.cols : imagen.cols / 2;
  Mat palabra(filasSalida, columnasSalida, CV_8UC1);
  Mat numeroRojo(filasSalida, columnasSalida, CV_8UC1);

  for (int i = 0; i < imagen.rows; ++i) {
    for (int j = 0; j < imagen.cols; ++j) {
      int grupo = j % 2;
      int filaDestino = i;
      int columnaDestino = j / 2;

      if (porFilas) {
        grupo = i % 2;
        filaDestino = i / 2;
        columnaDestino = j;
      } else if (patron == Tablero) {
        grupo = (i + j) % 2;
      }

      const Vec3b color = imagen.at<Vec3b>(i, j);
      if (grupo == grupoPalabra) {
        palabra.at<uchar>(filaDestino, columnaDestino) = color[0];
      } else {
        numeroRojo.at<uchar>(filaDestino, columnaDestino) = color[2];
      }
    }
  }

  // Umbrales comprobados en los tres PNG del simulacro.
  constexpr int umbralPalabra = 119;
  constexpr int umbralNumero = 112;
  Mat palabraRealzada, numeroRealzado;
  GaussianBlur(palabra, palabraRealzada, Size(5, 5), 1.73, 1.73);
  threshold(palabraRealzada, palabraRealzada, umbralPalabra, 255, THRESH_BINARY);
  medianBlur(numeroRojo, numeroRealzado, 5);
  threshold(numeroRealzado, numeroRealzado, umbralNumero, 255, THRESH_BINARY_INV);

  imshow("Palabra", palabraRealzada);
  imshow("Numero", numeroRealzado);
  waitKey(0);
  return 0;
}
