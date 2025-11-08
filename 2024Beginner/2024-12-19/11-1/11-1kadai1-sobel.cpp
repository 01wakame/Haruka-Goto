#include <stdio.h>
#include <opencv2/opencv.hpp>

void sobel(cv::Mat *im_in,cv::Mat*im_out,int h,int w);
int Threshold(int *hist);
void Thresholding(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int th);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: 11kadai1.exe <Image_Path>\n");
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
    cv::Mat im_sobel(h,w,CV_8UC1);
    
    sobel(&im_in,&im_sobel,h,w);

    //頻度値の計算
    int hist[256]={0};   
    for( int j=0 ; j<h ; j++ ){
        for( int i=0 ; i<w ; i++ ){
            int n = im_sobel.at<uchar>(j,i);
            hist[n]++;
        }
    }
    
    //閾値計算
    int th=Threshold(hist);

    //二値化処理
    Thresholding(&im_sobel,&im_out,h,w,th);
    
    //出力用カラー画像の用意
    cv::Mat im_color(h,w,CV_8UC3);
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int color=im_out.at<uchar>(j,i);
            im_color.at<cv::Vec3b>(j,i)=cv::Vec3b(color, color, color);
        }
    }
    
    //ハフ変換
    int theta_max=180,rho_max=sqrt(w*w+h*h);
    int hough[2*rho_max][theta_max];
    for(int j=0;j<2*rho_max;j++){
        for(int i=0;i<theta_max;i++){
            hough[j][i]=0;
        }
    }

    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int point=im_out.at<uchar>(j,i);
            if(point==255){
                for(int t=0;t<theta_max;t++){
                    double radian=t*(M_PI/180.0);
                    int r=floor(i*cos(radian)+j*sin(radian)+0.5);
                    r+=rho_max;
                    if(r>=0&&r<2*rho_max)   hough[r][t]++;
                }
            }
        }
    }

    //ρθ空間の可視化
    cv::Mat rhohough(2*rho_max,theta_max,CV_8UC1);
    for (int r = 0; r < 2 * rho_max; r++){
        for (int t = 0; t < theta_max; t++){
            rhohough.at<uchar>(r, t) = 255-hough[r][t];
        }
    }

    cv::imwrite("result/11-1/11-1rhotheta.bmp", rhohough);

    //ρθ空間をxy平面に変換して線を出力
    cv::Mat im_hough(2*rho_max,theta_max,CV_8UC1);
    for(int j=0;j<2*rho_max;j++){
        for(int i=0;i<theta_max;i++){
            im_hough.at<uchar>(j,i)=(uchar)hough[j][i];
            if(hough[j][i]>88) {
                double rho=j-rho_max;  
                double theta=i*M_PI/180; 
                double a,b;
                if(abs(sin(theta))>=1e-6){
                    a=-cos(theta)/sin(theta);
                    b=rho/sin(theta);

                    for(int x=0;x<w;x++){
                        int y=a*x+b;
                        if(y>0&&y<h){
                            im_color.at<cv::Vec3b>(y, x) = cv::Vec3b(255, 0, 0);
                        }else{
                            break;
                        }
                    }
                }
                else{
                    for(int y=0;y<h;y++){
                        im_color.at<cv::Vec3b>(y, rho) = cv::Vec3b(255, 0, 0);
                    }
                }
            }
        }
    }

    char name[100];
    sprintf(name, "result/11-1/11-1kadai1.bmp");
    cv::imwrite(name, im_color);

    return 0;
}

/*sobel filter*/
void sobel(cv::Mat *im_in,cv::Mat*im_out,int h,int w){
    int sobelx[9]={-1,0,1,-2,0,2,-1,0,1};
    int sobely[9]={1,2,1,0,0,0,-1,-2,-1};
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int c=0,sum[2]={0,0};
            for(int n=-1;n<=1;n++){
                for(int m=-1;m<=1;m++){
                    int x=i+m,y=j+n;
                    if(x>=0&&x<w&&y>=0&&y<h){
                        sum[0]+=im_in->at<uchar>(y,x)*sobelx[c];
                        sum[1]+=im_in->at<uchar>(y,x)*sobely[c];
                    }
                    c++;
                }
            }
            double value=sqrt(sum[0]*sum[0]+sum[1]*sum[1]);
            if(value>255) value=255;
            else if(value<0) value=0;
            im_out->at<uchar>(j,i)=(uchar)value;
        }
    }
}

void Average(int* hist,int start,int end,double *ave,double *count);
/* 平均値・画素値の計算 */
void Average(int* hist,int start,int end,double *ave,double *count){
    int sum=0;
    *count=0;
    for(int i=start;i<=end;i++){
        sum+=hist[i]*i;
        *count+=hist[i];
    }
    if(*count!=0) *ave=sum / *count;
    else *ave=0.0;
}

/* 閾値計算 */
int Threshold(int *hist){
    int th;
    double max=0.0,shigmab,m,m1,m2,w1,w2;
    for(int i=0;i<=255;i++){
        Average(hist,0,i,&m1,&w1);
        Average(hist,i+1,255,&m2,&w2);
        m=m1-m2;
        shigmab=w1*w2*(m*m);

        if(shigmab>max){ 
            max=shigmab;
            th=i;
        }
    }
    return th;
} 

/* 二値化 */
void Thresholding(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int th){
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int value=im_in->at<uchar>(j,i);
            if(value>=th)im_out->at<uchar>(j,i)=255;
            else im_out->at<uchar>(j,i)=0;
        }
    }
}