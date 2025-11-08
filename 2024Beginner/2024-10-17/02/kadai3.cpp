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

    /*画像サイスの測定
    int w=im_in.cols;
    int h=im_in.rows;
    printf("%d,%d",w,h);
    */

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

    //*2sizeの白紙画像の生成
    cv::Mat im_out(im_in.rows*2,im_in.cols*2,CV_8UC1);
    
    //im_outに成分を入力
   for(int j=0;j<im_in.rows;j++){
    for(int i=0;i<im_in.cols;i++){
        im_out.at<uchar>(j*2,i*2)=im_in.at<uchar>(j,i);
        im_out.at<uchar>(j*2+1,i*2)=im_in.at<uchar>(j,i);
        im_out.at<uchar>(j*2,i*2+1)=im_in.at<uchar>(j,i);
        im_out.at<uchar>(j*2+1,i*2+1)=im_in.at<uchar>(j,i);
    }
   } 


    // save image
    cv::imwrite( "out.bmp", im_out );
    

    return 0;
}