#include <stdio.h>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("05kadai1.exe <Image_Path>\n");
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

    //Filter Size
    int size;
    printf( "filtersize=" );
    scanf(" %d",&size);
    if(size % 2== 0){
        printf(" Input must be an odd number. ");
        return -1;
    }
    
    //注目画素から数えて何マスフィルタが存在するか
    int n = size/2;

    //filtersize squared
    int size2 = size*size;
    
    //averaging filter
    for( int j= n; j< h-n; j++ ){
        for( int i= n; i< w-n; i++ ){
            int sum=0;
            for( int m= j-n; m<= j+n; m++ ){
                for( int p= i-n; p<= i+n; p++ ){
                    sum+=im_in.at<uchar>(m,p)/size2;
                }
            }
            im_out.at<uchar>(j,i)=(uchar)sum;
        }
    }
    
    // save image
    cv::imwrite( "kadai1-3.bmp", im_out );

    return 0;
}

