#include <stdio.h>
#include <opencv2/opencv.hpp>
#include <math.h>

#define _USE_MATH_DEFINES  

int Laplacian(int j,int i,cv::Mat im_in);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("05kadai1.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 0 );

    //画像サイスの測定
    int w= im_in.cols;
    int h= im_in.rows;
    //printf("%d,%d",w,h);

    if ( !im_in.data ){
        printf("No image data \n");
        return -1;
    }

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

    //----- image processing ----
    cv::Mat im_out (h,w,CV_8UC3);

    //Laplacian filter
    for( int j= 1; j<= h-1; j++ ){
        for( int i= 1; i<= w-1; i++ ){
            int Value= Laplacian(j,i,im_in);
            if(Value<0){
                im_out.at<cv::Vec3b>(j,i)[1]=Value*(-1);
            }else if(Value<256){
                im_out.at<cv::Vec3b>(j,i)[0]=Value;
            }
        }
    }
    
    // save image
    cv::imwrite( "kadai3.bmp", im_out);

    return 0;
}


//Laplacian filter
int Laplacian(int j,int i,cv::Mat im_in){
    int sum=0;
        for( int m= -1; m<= 1; m++ ){
            for( int p= -1; p<= 1; p++ ){
                if(m==0&&p==0){
                    sum+=im_in.at<uchar>(j+m,i+p)*(-8);
                }else{
                    sum+=im_in.at<uchar>(j+m,i+p);
                }
            }
        }

    return sum;
}

