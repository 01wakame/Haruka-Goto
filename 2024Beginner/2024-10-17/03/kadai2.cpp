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

    //画像サイスの測定
    int w=im_in.cols;
    int h=im_in.rows;
    int wh=w*h;
    //printf("%d,%d",w,h);
    

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);


   //----- image processing ----
    cv::Mat im_out = im_in.clone();


    int a[2][w];
    for(int i=0;i<w;i++){
        a[0][i]=i; a[1][i]=i;  
        }

    srand((unsigned int)time(NULL));
    for(int k=0;k<2;k++){
        for(int i=0;i<w;i++){
            int random=rand()%w;
            int temp=a[k][i];
            a[k][i]=a[k][random];
            a[k][random]=temp;
        }
    }

    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            im_out.at<uchar>(j,i)=im_in.at<uchar>(j,a[0][i]);
        }
    }

    for (int i= 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            im_out.at<uchar>(j, i) = im_out.at<uchar>(a[0][j], i); 
        }
    }


    cv::imwrite( "Woman_deformed.bmp", im_out );
    

    return 0;
}