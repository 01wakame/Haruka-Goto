#include <stdio.h>
#include <opencv2/opencv.hpp>

uchar Averaging (int j,int i,cv::Mat *im_in,int size2,int n);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("07kadai1.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 0 );

    //画像サイスの測定
    int w= im_in.cols;
    int h= im_in.rows;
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
    cv::Mat im_out = im_in.clone();
    cv::Mat Ave(h-2,w-2,CV_8UC1);

    //Filter Size
    int size;
    printf( "filtersize=" );scanf(" %d",&size);
    if(size % 2== 0){
        printf(" Input must be an odd number. ");
        return -1;
    }
    
    int R;
    printf("ループ回数：");scanf("%d",&R);

    int n = size/2;
    //filtersize squared
    int size2 = size*size;
    
    //averaging filter

    for(int p=0;p<R;p++){
        for( int j= n; j< h-n; j++ ){
            for( int i= n; i< w-n; i++ ){      
                im_out.at<uchar>(j,i)= Averaging(j,i,&im_in,size2,n);
                Ave.at<uchar>(j-n,i-n)=im_out.at<uchar>(j,i);
            }
        }
        im_in = im_out.clone();
    }
    
    // save image
    cv::imwrite( "Woman5.bmp", Ave );

    return 0;
}


uchar Averaging (int j,int i,cv::Mat *im_in,int size2,int n){
    double sum=0.0;
        for( int m= -n; m<= n; m++ ){
            for( int p= -n; p<= n; p++ ){
                sum+=im_in->at<uchar>(j+m,i+p)/size2;
            }
        }
    return (uchar)sum;
}