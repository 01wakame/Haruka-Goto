#include <stdio.h>
#include <opencv2/opencv.hpp>
#include <math.h>

#define _USE_MATH_DEFINES  

uchar Gaussian(int j,int i,cv::Mat im_in,int n,double Shigma);
double Professor(int j,int i,cv::Mat im_in);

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
    cv::Mat im_out(h,w,CV_8UC1);
    cv::Mat Gaus(h,w,CV_8UC1);
    
    //int k;
    //printf("K:");scanf("%d",&k);

    int size=13;
    int Shigma=2.0;
    int n = size/2;

    for( int j= n; j<= h-1; j++ ){
        for( int i= 1; i<= w-1; i++ ){
            Gaus.at<uchar>(j,i)= Gaussian(j,i,im_in,n,Shigma);
        }
    }

    //Prof.Hasimoto filter
    for( int j= 1; j<= h-1; j++ ){
        for( int i= 1; i<= w-1; i++ ){
            double Value= Professor(j,i,Gaus);
            im_out.at<uchar>(j,i)=(uchar)Value;
            }
        }
    
    
    // save image
    cv::imwrite( "kadai3-2.bmp", im_out);

    return 0;

}

//Gaussian filter
uchar Gaussian(int j,int i,cv::Mat im_in,int n,double Shigma){
    double sum=0.0,W=0.0;
    double Gaus=1/(2*M_PI*Shigma*Shigma);

        for( int m= -n; m<= n; m++ ){
            for( int p= -n; p<=n; p++ ){
                double filter=Gaus*exp(-(p*p+m*m)/(2*Shigma*Shigma));
                sum+=im_in.at<uchar>(j+m,i+p)*filter;
                W += filter;
            }
        }         sum=sum/W;

    return (uchar)sum;
}

//Prof.Hasimoto filter
double Professor(int j,int i,cv::Mat im_in){
    double sum=0.0;
        for( int m= -1; m<= 1; m++ ){
            for( int p= -1; p<= 1; p++ ){
                if(m==0&&p==0){
                    sum+=im_in.at<uchar>(j+m,i+p)*4.00;
                }else if(m==0||p==0){
                    sum+=im_in.at<uchar>(j+m,i+p)*(-0.50);
                }else{
                    sum+=im_in.at<uchar>(j+m,i+p)*(-0.25);
                }
            }
        }
    return sum;
}
