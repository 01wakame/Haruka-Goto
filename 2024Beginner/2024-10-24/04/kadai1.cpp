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

    //画像サイスの測定
    int w=256;
    int h=256;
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
    cv::Mat im_out(h,w,CV_8UC3);

    
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            uchar pixcel_value=im_in.at<uchar>(j,i);
            if(pixcel_value<64){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b(255,4*pixcel_value,0);
            }else if(pixcel_value<128){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b(-4*pixcel_value,255,0);
            }else if(pixcel_value<192){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b(0,255,4*pixcel_value);
            }else{
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b(0,-4*pixcel_value,255);
            }
        }
    }

    // save image
    cv::imwrite( "Woman-pcolor.bmp", im_out );

    return 0;
}