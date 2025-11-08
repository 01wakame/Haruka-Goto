#include <stdio.h>
#include <opencv2/opencv.hpp>
#include <stdlib.h>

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

    //----- image processing ----
    cv::Mat im_out = im_in.clone();
    
int a=im_out.cols;
int *pixel_value;

pixel_value=(int*)malloc(sizeof(int)* a);

    for(int i=0;i<im_out.cols;i++){
        //j=256の画素値の保存
        pixel_value[i]=im_out.at<uchar>(256,i);
        //画素値を元に点を生成
        im_out.at<uchar>(256-pixel_value[i],i)=255;
    }
    
    //点と点を繋げる線を生成
    for(int i=0;i<im_out.cols;i++){
        if(pixel_value[i]<pixel_value[i+1]){
            for(int j=pixel_value[i];j<pixel_value[i+1];j++){
                im_out.at<uchar>(256-j,i+1)=255;
            }   
        }
        else if(pixel_value[i]>pixel_value[i+1]){
            for(int j=pixel_value[i];j>pixel_value[i+1];j--){
                im_out.at<uchar>(256-j,i+1)=255;
            }
        }
    }

    //j=256のbaselineの生成
    for(int i=0;i<im_out.cols;i++){
        im_out.at<uchar>(256,i)=255;
    }


    // save image
    cv::imwrite( "out.bmp", im_out );
    free(pixel_value);

    return 0;
}