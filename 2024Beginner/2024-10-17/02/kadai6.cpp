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
    cv::Mat im_out = im_in.clone();

    
    for(int j=0;j<h;j++){
        for(int i=0;i<w*0.5;i++){//赤色のオウムは画像左半分に存在しているため画像の半分に対してのみ処理を行う
            int blue=im_in.at<cv::Vec3b>(j,i)[0];
            int green=im_in.at<cv::Vec3b>(j,i)[1];
            int red=im_in.at<cv::Vec3b>(j,i)[2]; 
             
            if(red>blue+50&&red>green+50){//redの値とbule,greenの値が大きく離れている時のみ
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b(255,51,153);
                }
        }
    }

    // save image
    cv::imwrite( "Parrots_change.bmp", im_out );
    

    return 0;
}