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

  Mat ecualizadaGlobal;
  equalizeHist(foto, ecualizadaGlobal);

  // Tu turno. Aplica CLAHE a foto y muestra la salida en otra ventana.

  Ptr<CLAHE> clahe = createCLAHE();
  clahe->setClipLimit(5);
  clahe->setTilesGridSize(Size(8, 8));

  Mat ecualizadaCLAHE;
  clahe->apply(foto, foto);
  clahe->apply(foto, ecualizadaCLAHE);

  imshow("Foto gris", foto);
  imshow("Ecualizacion global", ecualizadaGlobal);
  imshow("Ecualizacion CLAHE", ecualizadaCLAHE);
  waitKey(0);
  return 0;
}
