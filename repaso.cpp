#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>

using namespace std;
using namespace cv;

int main(){

    Mat imagen1 = imread("practica_1.png");
    Mat imagen2 = imread("practica_2.png");
    Mat imagen3 = imread("practica_3.png");

    if(imagen1.empty() || imagen2.empty() || imagen3.empty()){
        cout<<"Error al cargar las imagenes"<<endl;
        return -1;
    }

    Mat imagenes[3] = {imagen1, imagen2, imagen3};

    const char *patrones[3] = {"Columnas", "Filas", "Tablero"};

    const char *ventanasPalabra[3] = {
        "Palabra 1", "Palabra 2", "Palabra 3"
    };

    const char *ventanasNumero[3] = {
        "Numero 1", "Numero 2", "Numero 3"
    };

    // Recorrer las tres imagenes
    for(int n=0;n<3;n++){

        Mat imagen = imagenes[n];

        cout<<"\nImagen "<<n+1<<endl;

        if(imagen.rows%2!=0 || imagen.cols%2!=0){
            cout<<"Dimensiones impares"<<endl;
            return -1;
        }

        Mat palabra, imgRuidoSal;

        int mayor = -1;
        int patron = 0;

        // Probar los tres patrones
        for(int p=0;p<3;p++){

            Mat pares, impares;

            if(p==1){
                pares = Mat::zeros(
                    Size(imagen.cols,imagen.rows/2), CV_8UC3);

                impares = Mat::zeros(
                    Size(imagen.cols,imagen.rows/2), CV_8UC3);
            }
            else{
                pares = Mat::zeros(
                    Size(imagen.cols/2,imagen.rows), CV_8UC3);

                impares = Mat::zeros(
                    Size(imagen.cols/2,imagen.rows), CV_8UC3);
            }

            int ruidoPares = 0;
            int ruidoImpares = 0;

            Vec3b pixelColor;

            // Recorrido de pixeles - Ejemplo 2
            for(int i=0;i<imagen.rows;i++){
                for(int j=0;j<imagen.cols;j++){

                    pixelColor = imagen.at<Vec3b>(i,j);

                    int grupo = j%2;
                    int fila = i;
                    int columna = j/2;

                    // Patron de filas
                    if(p==1){
                        grupo = i%2;
                        fila = i/2;
                        columna = j;
                    }

                    // Patron de tablero
                    if(p==2){
                        grupo = (i+j)%2;
                    }

                    // Separar pixeles y contar ruido
                    if(grupo==0){

                        pares.at<Vec3b>(fila,columna) = pixelColor;

                        if(pixelColor[0]==255 ||
                           pixelColor[1]==255 ||
                           pixelColor[2]==255){

                            ruidoPares++;
                        }
                    }
                    else{

                        impares.at<Vec3b>(fila,columna) = pixelColor;

                        if(pixelColor[0]==255 ||
                           pixelColor[1]==255 ||
                           pixelColor[2]==255){

                            ruidoImpares++;
                        }
                    }
                }
            }

            // Evidencia numerica
            int diferencia = ruidoPares-ruidoImpares;

            if(diferencia<0){
                diferencia = -diferencia;
            }

            cout<<patrones[p]<<endl;
            cout<<"Ruido pares: "<<ruidoPares<<endl;
            cout<<"Ruido impares: "<<ruidoImpares<<endl;
            cout<<"Diferencia: "<<diferencia<<endl;

            // Evidencia visual de las hipotesis
            if(n==0 && p==0){
                imshow("Columnas Pares",pares);
                imshow("Columnas Impares",impares);
            }

            if(n==0 && p==1){
                imshow("Filas Pares",pares);
                imshow("Filas Impares",impares);
            }

            // Seleccionar el patron correcto
            if(diferencia>mayor){

                mayor = diferencia;
                patron = p;

                if(ruidoPares<ruidoImpares){
                    palabra = pares;
                    imgRuidoSal = impares;
                }
                else{
                    palabra = impares;
                    imgRuidoSal = pares;
                }
            }
        }

        cout<<"Patron detectado: "<<patrones[patron]<<endl;


        // PROCESAMIENTO DE LA PALABRA

        Mat gris, imgGauss;

        // Ejemplo 2 - Unidad 1
        cvtColor(palabra,gris,COLOR_BGR2GRAY);

        // Ejemplo 6 - Unidad 2
        GaussianBlur(gris,imgGauss,Size(5,5),1.73,1.73);

        // Mejorar contraste mediante recorrido
        for(int i=0;i<imgGauss.rows;i++){
            for(int j=0;j<imgGauss.cols;j++){

                if(imgGauss.at<uchar>(i,j)>119){
                    imgGauss.at<uchar>(i,j)=255;
                }
                else{
                    imgGauss.at<uchar>(i,j)=0;
                }
            }
        }


        // PROCESAMIENTO DEL NUMERO

        Mat imgRuidoSuavizada;

        // Ejemplo 9 - Unidad 2
        medianBlur(imgRuidoSal,imgRuidoSuavizada,5);

        Vec3b pixelColor;

        int minimo[3]={255,255,255};
        int maximo[3]={0,0,0};

        // Buscar intensidades maximas y minimas
        for(int i=0;i<imgRuidoSuavizada.rows;i++){
            for(int j=0;j<imgRuidoSuavizada.cols;j++){

                pixelColor = imgRuidoSuavizada.at<Vec3b>(i,j);

                for(int c=0;c<3;c++){

                    if(pixelColor[c]<minimo[c]){
                        minimo[c]=pixelColor[c];
                    }

                    if(pixelColor[c]>maximo[c]){
                        maximo[c]=pixelColor[c];
                    }
                }
            }
        }

        // Identificar el canal con mayor contraste
        int canal=0;
        int contrasteMayor=-1;

        for(int c=0;c<3;c++){

            int contraste=maximo[c]-minimo[c];

            cout<<"Contraste canal "<<c<<": "<<contraste<<endl;

            if(contraste>contrasteMayor){
                contrasteMayor=contraste;
                canal=c;
            }
        }

        cout<<"Canal seleccionado: "<<canal<<endl;

        Mat numero = Mat::zeros(
            Size(imgRuidoSal.cols,imgRuidoSal.rows), CV_8UC1);

        // Revelar el numero mediante recorrido
        for(int i=0;i<imgRuidoSuavizada.rows;i++){
            for(int j=0;j<imgRuidoSuavizada.cols;j++){

                pixelColor=imgRuidoSuavizada.at<Vec3b>(i,j);

                if(pixelColor[canal]>112){
                    numero.at<uchar>(i,j)=0;
                }
                else{
                    numero.at<uchar>(i,j)=255;
                }
            }
        }

        // Mostrar resultados
        namedWindow(ventanasPalabra[n],WINDOW_FREERATIO);
        namedWindow(ventanasNumero[n],WINDOW_FREERATIO);

        imshow(ventanasPalabra[n],imgGauss);
        imshow(ventanasNumero[n],numero);
    }

    waitKey(0);
    destroyAllWindows();

    return 0;
}