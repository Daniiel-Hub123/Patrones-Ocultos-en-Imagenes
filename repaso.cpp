#include <iostream>
#include <string>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>

using namespace std;
using namespace cv;

int main(){
    Mat imagen1, imagen2, imagen3, imagen, numero, palabraEc, numeroEc;
    Mat imagenes[3], capas[2], canales[3];
    Mat actual, anterior, resta, gris, media;
    Mat lienzo, frame, tmp, grisF;

    imagen1 = imread("imagenes/practica_1.png");
    imagen2 = imread("imagenes/practica_2.png");
    imagen3 = imread("imagenes/practica_3.png");

    imagenes[0] = imagen1;
    imagenes[1] = imagen2;
    imagenes[2] = imagen3;
    string nombres[3] = {"practica_1.png", "practica_2.png", "practica_3.png"};
    string patrones[3] = {"filas", "columnas", "damero"};
    string canalesBGR[3] = {"B", "G", "R"};
    int pasoFila[3] = {0, 1, 1};
    int pasoColumna[3] = {1, 0, 1};
    int vecinoFila[4] = {-1, 1, 0, 0};
    int vecinoColumna[4] = {0, 0, -1, 1};
    bool procesada = false;
    const int ancho = 340, alto = 180;
    lienzo = Mat::zeros(Size(3*ancho, 3*alto), CV_8UC3);

    for(int archivo=0; archivo<3; archivo++){
        imagen = imagenes[archivo];
        string titulo = nombres[archivo];
        if(imagen.empty() || imagen.rows<2 || imagen.cols<2){
            cerr << "No se pudo leer imagenes/" << titulo << endl;
            continue;
        }
        procesada = true;

        cout << titulo << endl;
        // Si dos pixeles cercanos son de la misma capa, suelen parecerse.
        // Usamos la resta del Ejemplo 5 en derecha, abajo y diagonal. Gana el promedio mas bajo.
        int mejor = 0;
        double menor = 0;
        for(int p=0; p<3; p++){
            int filas = imagen.rows-pasoFila[p];
            int columnas = imagen.cols-pasoColumna[p];
            actual = imagen(Rect(0,0,columnas,filas));
            anterior = imagen(Rect(pasoColumna[p],pasoFila[p],columnas,filas));
            absdiff(actual, anterior, resta);

            double sumaDiferencias = 0;
            for(int i=0;i<resta.rows;i++){
                for(int j=0;j<resta.cols;j++){
                    Vec3b pixelColor = resta.at<Vec3b>(i,j);
                    sumaDiferencias += pixelColor[0]+pixelColor[1]+pixelColor[2];
                }
            }
            double puntaje = sumaDiferencias/(3.0*filas*columnas);
            cout << patrones[p] << ": " << puntaje << endl;
            if(p==0 || puntaje<menor){
                menor = puntaje;
                mejor = p;
            }
        }
        cout << "Patron elegido: " << patrones[mejor] << endl;

        // Cada patron divide los pixeles en pares e impares:
        // filas (i % 2), columnas (j % 2) o damero ((i + j) % 2).
        capas[0] = Mat::zeros(Size(imagen.cols, imagen.rows), CV_8UC3);
        capas[1] = Mat::zeros(Size(imagen.cols, imagen.rows), CV_8UC3);
        for(int i=0; i<imagen.rows; i++){
            for(int j=0; j<imagen.cols; j++){
                int capa = i%2;
                if(mejor==1) capa = j%2;
                if(mejor==2) capa = (i+j)%2;

                Vec3b pixelColor = imagen.at<Vec3b>(i,j);
                capas[capa].at<Vec3b>(i,j) = pixelColor;

                // El pixel original va en su capa. Para la otra usamos
                // vecinos de arriba y abajo, izquierda y derecha, o los cuatro.
                int azul = 0, verde = 0, rojo = 0, vecinos = 0;
                for(int v=0; v<4; v++){
                    if(mejor==0 && v>=2) continue;
                    if(mejor==1 && v<2) continue;
                    int y = i+vecinoFila[v], x = j+vecinoColumna[v];
                    if(y<0 || y>=imagen.rows || x<0 || x>=imagen.cols) continue;

                    Vec3b vecino = imagen.at<Vec3b>(y,x);
                    azul += vecino[0];
                    verde += vecino[1];
                    rojo += vecino[2];
                    vecinos++;
                }

                capas[1-capa].at<Vec3b>(i,j) = Vec3b(azul/vecinos, verde/vecinos, rojo/vecinos);
            }
        }

        // La mediana limpia el ruido en B, G y R. Para buscar el numero,
        // medimos cuanto varia cada canal frente al promedio de los otros dos.
        int capaNumero = 0, canalNumero = 0;
        double mayor = -1;
        double cantidadPixeles = double(imagen.rows)*imagen.cols;
        for(int k=0; k<2; k++){
            for(int c=0;c<3;c++){
                gris = Mat::zeros(Size(imagen.cols, imagen.rows), CV_8UC1);
                Vec3b pixelColor;
                for(int i=0;i<gris.rows;i++){
                    for(int j=0;j<gris.cols;j++){
                        pixelColor = capas[k].at<Vec3b>(i,j);
                        gris.at<uchar>(i,j) = pixelColor[c];
                    }
                }
                medianBlur(gris, media, 5);
                canales[c] = media.clone();
            }

            for(int c=0;c<3;c++){
                double suma = 0, sumaCuadrados = 0;
                int otro1 = (c+1)%3, otro2 = (c+2)%3;
                for(int i=0; i<imagen.rows; i++){
                    for(int j=0; j<imagen.cols; j++){
                        double diferencia = canales[c].at<uchar>(i,j) -
                            (canales[otro1].at<uchar>(i,j)+canales[otro2].at<uchar>(i,j))/2.0;
                        suma += diferencia;
                        sumaCuadrados += diferencia*diferencia;
                    }
                }
                double promedioDiferencias = suma/cantidadPixeles;
                double varianza = sumaCuadrados/cantidadPixeles-promedioDiferencias*promedioDiferencias;
                cout << "capa " << k << ", canal " << canalesBGR[c] << ": " << varianza << endl;
                if(varianza>mayor){
                    mayor = varianza;
                    capaNumero = k;
                    canalNumero = c;
                    numero = canales[c];
                }
            }
        }

        // El numero sale del canal que mas varia; la palabra queda en la otra capa.
        cout << "numero: capa " << capaNumero << ", canal " << canalesBGR[canalNumero] << endl;
        cout << "palabra: capa " << 1-capaNumero << endl;

        frame = capas[1-capaNumero];
        Vec3b pixelColor;
        grisF = Mat::zeros(Size(frame.cols, frame.rows), CV_8UC1);
        for(int i=0;i<frame.rows;i++){
            for(int j=0;j<frame.cols;j++){
                pixelColor = frame.at<Vec3b>(i,j);
                grisF.at<uchar>(i,j) = 0.114*pixelColor[0]+0.587*pixelColor[1]+pixelColor[2]*0.299;
            }
        }
        equalizeHist(grisF, palabraEc);
        equalizeHist(numero, numeroEc);

        frame = imagen;
        double escala = double(ancho-12)/frame.cols;
        if(escala*frame.rows>alto-28) escala = double(alto-28)/frame.rows;
        resize(frame, frame, Size(), escala, escala);
        int x = (ancho-frame.cols)/2;
        int y = archivo*alto+24;
        frame.copyTo(lienzo(Rect(x,y,frame.cols,frame.rows)));

        cvtColor(palabraEc, tmp, COLOR_GRAY2BGR);
        resize(tmp, tmp, Size(), escala, escala);
        tmp.copyTo(lienzo(Rect(x+ancho,y,tmp.cols,tmp.rows)));

        cvtColor(numeroEc, tmp, COLOR_GRAY2BGR);
        resize(tmp, tmp, Size(), escala, escala);
        tmp.copyTo(lienzo(Rect(x+2*ancho,y,tmp.cols,tmp.rows)));

    }

    if(!procesada) return 1;
    namedWindow("Original | Palabra | Numero", WINDOW_AUTOSIZE);
    imshow("Original | Palabra | Numero", lienzo);
    waitKey(0);
    destroyAllWindows();
    return 0;
}