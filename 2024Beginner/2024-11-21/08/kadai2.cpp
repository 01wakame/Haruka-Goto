#include <stdio.h>
#include <opencv2/opencv.hpp>

uchar Bilinear(cv::Mat *im_in,double dx,double dy,double dxdy,int j,int i);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: 08kadai2.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 0 );

    
    if ( !im_in.data ){
        printf("No image data \n");
        return -1;
    }

    int w=im_in.cols;
    int h=im_in.rows;

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);
    
    

    //----- image processing ----
    cv::Mat im_out = im_in.clone();
    
    double dx,dy;
    printf("dx=");scanf("%lf",&dx);
    printf("dy=");scanf("%lf",&dy);
    double dxdy=dx*dy;

    double dis,sum=0.0;
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(j<=h-1&&i<=w-1){
                uchar value;
                value=Bilinear(&im_in,dx,dy,dxdy,j,i);
                im_out.at<uchar>(j,i)=value;
                dis=(im_in.at<uchar>(j,i)-im_out.at<uchar>(j,i));
                sum+=(dis*dis);
            }else{
                im_out.at<uchar>(j,i)=0;
            }
        }
    }
    printf("ε=%.2lf\n",sum);

    //save image
    cv::imwrite( "result/08kadai2/shifted_Woman.bmp", im_out );

    return 0;
}

//Bilinear interpolation
uchar Bilinear(cv::Mat *im_in,double dx,double dy,double dxdy,int j,int i){
    int A,B,C,D;
    A=im_in->at<uchar>(j,i);
    B=im_in->at<uchar>(j,i+1);
    C=im_in->at<uchar>(j+1,i);
    D=im_in->at<uchar>(j+1,i+1);
    
    double x,y;
    x=C*dy*(1-dx)+D*dx*dy;
    y=A*(1-dx)*(1-dy)+B*dx*(1-dy);

    return (uchar)x+y;
}