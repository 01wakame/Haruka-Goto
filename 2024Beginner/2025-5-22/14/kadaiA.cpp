#include<stdio.h>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv )
{
    // get arguments 0760 0400
    if ( argc != 3 ){
        printf("usage: kadaiC.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_one = cv::imread( argv[1], 0 );
    cv::Mat im_two = cv::imread( argv[2], 0 );

    int w= im_one.cols;
    int h= im_one.rows;

    if ( !im_one.data || !im_two.data){
        printf("No image data \n");
        return -1;
    }

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_one );
    imshow("Display Image", im_two );
    cv::waitKey(0);

    //----- image processing ----
    cv::Mat im_out(h,w,CV_8UC1);

    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            im_out.at<uchar>(j,i)=abs(im_one.at<uchar>(j,i)-im_two.at<uchar>(j,i));
        }
    }


    // save image
    cv::imwrite( "kadaiA.bmp", im_out );

    return 0;

}