#include <stdio.h>
#include <opencv2/opencv.hpp>
#include<math.h>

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
   //cv::Mat im_out = im_in.clone();

    int a[w*h],n=0;
    double ave=0;

    for(int i=0;i<w;i++){
        for(int j=0;j<h;j++){
            a[n]=im_in.at<uchar>(j,i);
            ave+=a[n];
            n++;
        }
    }

    ave=ave/(w*h);
    double dev=0,stdev;

    for(int i=0;i<w*h;i++){
        dev+=(a[i]-ave)*(a[i]-ave);
    }

    stdev=sqrt(dev/(w*h));

    printf("Average=%.2lf\nStandard Deviation=%.2lf\n",ave,stdev);

   //cv::imwrite( "Woman_deformed.bmp", im_out );
    

    return 0;
}
