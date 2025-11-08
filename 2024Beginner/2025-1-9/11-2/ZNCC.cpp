#include <stdio.h>
#include <opencv2/opencv.hpp>

//ZNCC 相互相関係数

double Average(cv::Mat *im_in);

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

    double R_ZNCC , max , ave_in , ave_temp;
    int max_x , max_y;
    ave_in   = Average( &im_in);
    ave_temp = Average( &im_temp );
    max_x = max_y = 0;
    max = -1.0;
    for( int y = 0 ; y < h-H+1 ; y++ ){
        for( int x = 0 ; x < w-W+1 ; x++ ){
            double a,b,a_b;
            a=b=a_b=0.0;
            for( int j = 0 ; j < H ; j++ ){
                for( int i = 0 ; i < W ; i++ ){
                    uchar I ,T;
                    I = im_in.at  <uchar>(y+j,x+i);
                    T = im_temp.at<uchar>(j,i);
                    a_b +=( I-ave_in )*( T-ave_temp );
                    a   +=( I-ave_in )*( I-ave_in );
                    b   +=( T-ave_temp )*( T-ave_temp );
                }
            }
            R_ZNCC = a_b/(sqrt(a)*sqrt(b));
            //printf("%lf  ",R_NCC);
            if( R_ZNCC > max ){
                max = R_ZNCC;
                max_x = x;
                max_y = y;
            }
        }
    }

    printf("%d,%d\n",max_x,max_y);
    cv::Mat im_out = im_in.clone();

    for(int j = max_y-1 ; j <= max_y + H; j++){
        if (max_x - 1 >= 0 && max_x - 1 < w)
        im_out.at<uchar>( j , max_x-1 ) = 255;
        if (max_x + W >= 0 && max_x + W < w)
        im_out.at<uchar>( j , max_x+W ) = 255;
    }
    for(int i = max_x-1 ; i <= max_x + W; i++ ){
        if (max_y - 1 >= 0 && max_y - 1 < h)
        im_out.at<uchar>( max_y-1 , i ) = 255;
        if (max_y + H >= 0 && max_y + H < h)
        im_out.at<uchar>( max_y+H , i ) = 255;
    }


    char name[100];
    sprintf(name, "result/11-2/11-2ZNCC.bmp");
    cv::imwrite(name, im_out);
    


    return 0;
}

double Average(cv::Mat *im_in){
    unsigned long int sum=0;
    for( int j = 0 ; j < im_in->rows ; j++ ){
        for( int i = 0 ;i< im_in->cols ; i++ ){
            sum+=im_in->at<uchar>(j,i);
        }
    }
    return ( double )( sum / ( im_in->rows*im_in->cols ) );
}