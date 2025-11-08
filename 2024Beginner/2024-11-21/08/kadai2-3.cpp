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
    
    double dx=0,dy=0;
    double dxdy;
    double eps[99];

    double dis,sum=0.0;
    for(int c=0;dx<=0.9;c++){
        dx+=0.1;dy=dx;
        dxdy=dx*dy;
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
        eps[c]=sum;
        //printf("dx=%lf,dy=%lfの時→ε[%d]=%lf\n",dx,dy,c,eps[c]);
    }
    for(int i=0;i<9;i++){
        printf("%.2lf,",eps[i]);
        if(i%9==0&&i!=0){
            printf("\n");
        }
    }printf("\n");
    double o=0;
    for(int i=0;i<99;i++){
        //printf("%.2lf,",o+=0.01);
    }
    

    //save image
    cv::imwrite("result/08kadai2/shifted_Woman.bmp", im_out );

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
    x=C*(dy-dxdy)+D*dxdy;
    y=A*(1-dx)*(1-dy)+B*(dx-dxdy);

    return (uchar)x+y;
}