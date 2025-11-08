#include <stdio.h>
#include <opencv2/opencv.hpp>
#include <math.h>

//#define _USE_MATH_DEFINES  

uchar Gaussian(int j,int i,cv::Mat *im_in,int n,double Shigma);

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
    cv::Mat im_out = im_in.clone();

    int size;
    double Shigma;
    printf("filter size：");scanf("%d",&size);
    printf("standard deviation：");scanf("%lf",&Shigma);

    int n = size/2;
    for( int j= n; j<= h-n; j++ ){
        for( int i= n; i<= w-n; i++ ){
            im_out.at<uchar>(j,i)= Gaussian(j,i,&im_in,n,Shigma);
        }
    }
    
    // save image
    cv::imwrite( "kadai2.bmp", im_out);

    return 0;
}

//Gaussian filter
uchar Gaussian(int j,int i,cv::Mat *im_in,int n,double Shigma){
    double sum=0.0,W=0.0;
    double Gaus=1/(2*M_PI*Shigma*Shigma);

        for( int m= -n; m<= n; m++ ){
            for( int p= -n; p<=n; p++ ){
                double filter=Gaus*exp(-(p*p+m*m)/(2*Shigma*Shigma));
                sum+=im_in->at<uchar>(j+m,i+p)*filter;
                W += filter;
            }
        }         sum=sum/W;

    return (uchar)sum;
}


