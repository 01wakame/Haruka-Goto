#include <stdio.h>
#include <opencv2/opencv.hpp>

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

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

    //----- image processing ----
    cv::Mat im_out = im_in.clone();

//upside down
int i,j;
    for(i=0;i<255;i++){
        for(j=0;j<255;j++){
            im_out.at<uchar>(i,j)=im_in.at<uchar>(255-i,255-j);
        }
    }


    // save image
    cv::imwrite( "out.bmp", im_out );

    return 0;
}