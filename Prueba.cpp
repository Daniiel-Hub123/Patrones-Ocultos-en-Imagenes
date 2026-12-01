#include <iostream>
#include <string>
#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

int main()
{
  string ruta;
  cout << "Ruta de la imagen: ";
  getline(cin, ruta);

  Mat imagen = imread(ruta, IMREAD_COLOR);
  if (imagen.empty())
  {
    cerr << "No se pudo cargar la imagen." << endl;
    return 1;
  }

  return 0;
}
