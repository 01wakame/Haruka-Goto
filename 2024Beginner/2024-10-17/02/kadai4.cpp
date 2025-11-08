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
    cv::Mat im_in = cv::imread( argv[1], 1);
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
    cv::Mat im_out (h,w,CV_8UC1);

    
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int blue=im_in.at<cv::Vec3b>(j,i)[0];
            int green=im_in.at<cv::Vec3b>(j,i)[1];
            int red=im_in.at<cv::Vec3b>(j,i)[2]; 
            
            if(green>blue&&green>red){
                im_out.at<uchar>(j,i)=255;
                }
            else{
                im_out.at<uchar>(j,i)=0;
                }
        }
    }

    // save image
    cv::imwrite( "cucumber.bmp", im_out );
    

    return 0;
}