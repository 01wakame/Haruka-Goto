#include <stdio.h>
#include <opencv2/opencv.hpp>
#include <climits>

//SSDA 残差

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 3 ){
        printf("usage: 11-2NCC.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in   = cv::imread( argv[1], 0 );
    cv::Mat im_temp = cv::imread( argv[2], 0 );
    if ( !im_in.data || !im_temp.data ){
        printf("No image data \n");
        return -1;
    }

    //画像サイスの測定
    int w ,h ,W ,H ;
    w = im_in.cols   ; h = im_in.rows ;
    W = im_temp.cols ; H = im_temp.rows ;
    //printf("%d,%d\n",w,h);
    

    // show image
   // cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("In Image", im_in );
    imshow("template Image", im_temp );
    cv::waitKey(0);

    int min_x,min_y;
    min_x = min_y = 0;
    unsigned long int min;
    min = ULONG_MAX;
    for( int y = 0 ; y < h-H+1 ; y++ ){
        for( int x = 0 ; x < w-W+1 ; x++ ){
            unsigned long int R_SSDA;
            R_SSDA = 0;  
            for( int j = 0 ; j < H ; j++ ){
                for( int i = 0 ; i < W ; i++ ){
                    uchar I ,T;
                    I = im_in.at  <uchar>(y+j,x+i);
                    T = im_temp.at<uchar>(j,i);
                    R_SSDA += abs(I-T);
                }
                if( min < R_SSDA )  {
                    break;
                }
            }
            if( min > R_SSDA){
                min = R_SSDA;
                min_x = x;
                min_y = y;
            }
        }
    }
    
    printf("%d,%d\n",min_x,min_y);
    cv::Mat im_out = im_in.clone();

    for(int j = min_y-1 ; j <= min_y + H; j++){
        if (min_x - 1 >= 0 && min_x - 1 < w)
        im_out.at<uchar>( j , min_x-1 ) = 255;
        if (min_x + W >= 0 && min_x + W < w)
        im_out.at<uchar>( j , min_x+W ) = 255;
    }
    for(int i = min_x-1 ; i <= min_x + W; i++ ){
        if (min_y - 1 >= 0 && min_y - 1 < h)
        im_out.at<uchar>( min_y-1 , i ) = 255;
        if (min_y + H >= 0 && min_y + H < h)
        im_out.at<uchar>( min_y+H , i ) = 255;
    }


    char name[100];
    sprintf(name, "result/11-2/11-2SSDA.bmp");
    cv::imwrite(name, im_out);
    


    return 0;
}