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
    cv::Mat im_in = cv::Mat::zeros(500,500,CV_8UC3);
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

    double ci[3]={0.3*w,0.7*w,0.5*w};//wの中心座標
    double cj[3]={0.7*h,0.7*h,0.3*h};//hの中心座標
    double R=(0.3*w)*(0.3*w);//半径*半径

    for(int k=0;k<3;k++){
        for(int j=0;j<h;j++){
            for(int i=0;i<w;i++){
            double di=i-ci[k];
            double dj=j-cj[k];
            double D=di*di+dj*dj;

            //円の公式を利用
            if(D <= R ){
                im_out.at<cv::Vec3b>(j,i)[k]=255;
            } 
        }
    }
    }
    
    // save image
    cv::imwrite( "rgb-circles.bmp", im_out );
    

    return 0;
}