#include <stdio.h>
#include <opencv2/opencv.hpp>
//binarize-ptile

double Percent(double h, double w,double X,double r);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: 09binarize-ptile.exe <Image_Path>\n");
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

    //画像内の円の比率
    double persent,r=65.0,x=214.4;//r=円の直径，x=水平視野
    persent=Percent(h,w,x,r/2);

    //頻度値の計算
    int a[256]={0};   
    int sumsum=0;
    for( int j=0 ; j<h ; j++ ){
        for( int i=0 ; i<w ; i++ ){
            int n = im_in.at<uchar>(j,i);
            a[n]++;
        }
    }
    
    int sum=0;
    
    //円の割合と画像の大きさを計算し円の割合分のピクセルを計算する
    double th_value = (h*w)*persent ; 
    
    //閾値計算
    int th;
    for( int i=1 ; i<256 ; i++ ) {
        sum+=a[i];
        if(sum>th_value){
            th=i;
            break;
        }
    }

    //printf("sum2=%d\n",sum2);
    printf("th=%d\n",th);

    cv::Mat im_out(h,w,CV_8UC1);

    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int value=im_in.at<uchar>(j,i);
            if(value>=th) im_out.at<uchar>(j,i)=255;
            else im_out.at<uchar>(j,i)=0;
        }
    }

    cv::imwrite( "result/09binarize/ptile.bmp", im_out );

    return 0;
}

/*
円の面積が画像全体の何割を占めているか計算する関数
*/
double Percent ( double h, double w , double X , double r ){
    double Y, CS, S;
    Y = ( (X*h)/w );//垂直視野
    S = X*Y ;//画像の面積
    CS = r*r*M_PI ;//画像内の円の面積

    return ( CS/S );
}