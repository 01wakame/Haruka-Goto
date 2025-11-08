#include <stdio.h>
#include <opencv2/opencv.hpp>
//binarize-shtsu

void Average(int* a,int start,int end,double *ave,double *count);


int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: 09binarize-ohtsu.exe <Image_Path>\n");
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
    //printf("%d,%d\n",w,h);
    

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

    cv::Mat im_out(h,w,CV_8UC1);

    //頻度値の計算
    int a[256]={0};   
    int sumsum=0;
    for( int j=0 ; j<h ; j++ ){
        for( int i=0 ; i<w ; i++ ){
            int n = im_in.at<uchar>(j,i);
            a[n]++;
        }
    }
    
    //閾値計算
    int th;
    double max=0.0,shigmab,m;
    for(int i=0;i<=255;i++){
        double m1,m2;
        double w1=0.0,w2=0.0;
        Average(a,0,i,&m1,&w1);
        Average(a,i+1,255,&m2,&w2);
        m=m1-m2;
        shigmab=w1*w2*(m*m);

        if(shigmab>max){ 
            max=shigmab;
            th=i;
        }
    }

    //二値化処理
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int value=im_in.at<uchar>(j,i);
            if(value>=th) im_out.at<uchar>(j,i)=255;
            else im_out.at<uchar>(j,i)=0;
        }
    }




    cv::imwrite( "result/09binarize/ohtsu.bmp", im_out );

    return 0;
}


/*
平均値・画素値を計算する
*/
void Average(int* a,int start,int end,double *ave,double *count){
    int sum=0;
    *count=0;
    for(int i=start;i<=end;i++){
        sum+=a[i]*i;
        *count+=a[i];
    }
    if(*count!=0) *ave=sum / *count;
    else *ave=0.0;
}



