#include <stdio.h>
#include <opencv2/opencv.hpp>


int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 3 ){
        printf("usage: opencv_sample.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 1 );

    //画像サイスの測定
    int w=im_in.cols;
    int h=im_in.rows;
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
    cv::Mat im_out=cv::imread( argv[2], 1 );
    cv::Mat im_mask(h,w,CV_8UC1);

        for(int j=0;j<h;j++){
            for(int i=0;i<w;i++){
                uchar color[3];
                color[0]=im_in.at<cv::Vec3b>(j,i)[0];
                color[1]=im_in.at<cv::Vec3b>(j,i)[1];
                color[2]=im_in.at<cv::Vec3b>(j,i)[2];
                //マスク画像の生成
                if(color[0]>color[1]+50&&color[0]>color[2]+50){
                    im_mask.at<uchar>(j,i)=0;
                }else{
                    im_mask.at<uchar>(j,i)=255;
                }
                
                //マスク画像を利用して背景と合わせる
                if(im_mask.at<uchar>(j,i)==255){
                    im_out.at<cv::Vec3b>(j,i)=im_in.at<cv::Vec3b>(j,i);
                }
            }
        }

    // save image
    cv::imwrite( "kadai2.bmp", im_out );

    return 0;
}

