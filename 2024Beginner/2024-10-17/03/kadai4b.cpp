#include <stdio.h>
#include <opencv2/opencv.hpp>
#include<math.h>

double average(int wh,double a[]);
double Standard_Deviation(int wh,double a[]);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: opencv_sample.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 0 );
    if ( !im_in.data ){
        printf("No image data \n");
        return -1;
    }

    //画像サイスの測定
    int w=im_in.cols;
    int h=im_in.rows;
    //printf("%d,%d",w,h);
    

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);


   //----- image processing ----
   cv::Mat im_out = im_in.clone();

    int n=0;
    double  a[w*h],b[w*h];
    double ave[2],stdev[2];

    for(int i=0;i<w;i++){
         for(int j=0;j<h;j++){
            a[n++]=im_in.at<uchar>(j,i);
        }
    }

    ave[0]=average(w*h,a);
    stdev[0]=Standard_Deviation(w*h,a);

    n=0;
    for(int i=0;i<w;i++){
         for(int j=0;j<h;j++){
            b[n++]=((a[n]-ave[0])/stdev[0])*32+128;
        }
    }

   ave[1]=average(w*h,b);
   stdev[1]=Standard_Deviation(w*h,b);

    printf("Average=%.2lf\nStandard Deviation=%.2lf\n",ave[1],stdev[1]);

n=0;
 for(int i=0;i<w;i++){
         for(int j=0;j<h;j++){
            im_out.at<uchar>(j,i)=b[n++];
        }
    }


   cv::imwrite( "Woman_normalized.bmp", im_out );
    
    return 0;
}

double average(int wh,double a[]){
    double ave=0;
    for(int i=0;i<wh;i++){
        ave+=a[i];
    }
    return ave=ave/wh;
}

double Standard_Deviation(int wh,double a[]){
    double ave=average(wh,a);
    double dev=0;
    for(int i=0;i<wh;i++){
        dev+=(a[i]-ave)*(a[i]-ave);
    }

    return dev=sqrt(dev/(wh));
}
