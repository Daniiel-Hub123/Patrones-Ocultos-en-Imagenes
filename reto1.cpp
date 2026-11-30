#include <iostream>
#include <cmath>
#include <cstdlib>
#include <opencv2/core/core.hpp>
#include <opencv2/imgcodecs/imgcodecs.hpp>

using namespace std;
using namespace cv;


int main (int argc, char* argv[]){

    Mat subA, subB;
    double sumH = 0;
    double sumV = 0;
    double sumD = 0;

    if (argc < 2){
        cout << "faltan argumentos"<< endl;
        return 1;
    }

    Mat img = imread(argv[1]);
    
    if(img.empty()){
        cout << "No se pudo leer la imagen";
        return 1;
    }


    for (int i = 0; i < img.rows; i++)
    {
        for (int j = 0; j < img.cols-1; j++)
        {
            for (int c = 0; c < 3; c++)
            {
                sumH += abs(img.at<Vec3b>(i,j)[c] - img.at<Vec3b>(i, j+1)[c]);
            }
            
        }
        
    }
    
    for (int i = 0; i < img.rows - 1; i++)
    {
        for (int j = 0; j < img.cols; j++)
        {
            for (int c = 0; c < 3; c++)
            {
                sumV += abs(img.at<Vec3b>(i,j)[c] - img.at<Vec3b>(i + 1, j)[c]);
            }
            
        }
        
    }

    for (int i = 0; i < img.rows - 1; i++)
    {
        for (int j = 0; j < img.cols - 1; j++)
        {
            for (int c = 0; c < 3; c++)
            {
                sumD += abs(img.at<Vec3b>(i,j)[c] - img.at<Vec3b>(i+1, j+1)[c]);
            }
            
        }
        
    }

    double promH = sumH / (img.rows * (img.cols -1 ));
    double promV = sumV / ((img.rows - 1) * (img.cols));
    double promD = sumD / ((img.rows - 1) * (img.cols -1 ));

    int modo;

    if (promH <= promV && promH <= promD){
        modo = 1;
    }else if(promV <= promH && promV <= promD){
        modo = 0;
    }else{
        modo = 2;
    }

    if (modo == 0 || modo == 2){
        subA = Mat::zeros(Size(img.cols/2, img.rows), CV_8UC3);
        subB = Mat::zeros(Size(img.cols/2, img.rows), CV_8UC3);
    }else if (modo == 1){
        subA = Mat::zeros(Size(img.cols, img.rows/2), CV_8UC3);
        subB = Mat::zeros(Size(img.cols, img.rows/2), CV_8UC3);
    }

    int limC = ((img.cols / 2) * 2);
    int limR = ((img.rows / 2) * 2);
    
    for (int i = 0; i < limR; i++)
    {
        for (size_t j = 0; j < limC; j++)
        {
            Vec3b p = img.at<Vec3b>(i,j);
            if (modo == 0){
                if (j%2 == 0){
                    subA.at<Vec3b>(i,j/2) = p;
                }else{
                    subB.at<Vec3b>(i,j/2) = p;
                }
            }

            if ( modo == 1){
                if (j%2 == 1){
                    subA.at<Vec3b>(i/2,j) = p;
                }else
                {
                    subB.at<Vec3b>(i/2, j) = p;
                }

            }
            
            if(modo == 2){
                if((j+i) % 2 == 0){
                    subA.at<Vec3b>(i, j/2) = p;
                }else{
                    subB.at<Vec3b>(i, j/2) = p;
                }
            }
                
        }
        
    }
    imwrite("subA.png", subA);
    imwrite("subB.png", subB);
    

    return 0;
}