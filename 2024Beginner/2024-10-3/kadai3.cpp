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
    cv::Mat im_in = cv::imread( argv[1], 1 );
    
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

int i,j;
    cv::Vec3b color =cv::Vec3b(255,255,255);
    for(i=0;i<640;i++)
    {
        for(j=0;j<480;j++)
        {
             im_out.at<cv::Vec3b>(j,i)=color;
        }
    }
    cv::circle(im_out, cv::Point(320, 240), 100, cv::Scalar(0, 0, 255), -1,cv::LINE_AA);
    


    // save image
    cv::imwrite( "out.bmp", im_out );

    return 0;
}