#include <stdio.h>
#include <opencv2/opencv.hpp>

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
    
    //canny法によるエッジ検出
    cv::Mat im_canny(h,w,CV_8UC1); 
    Canny(im_in,im_canny,50,150);

    //出力用カラー画像の用意
    cv::Mat im_color(h,w,CV_8UC3);
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int color=im_in.at<uchar>(j,i);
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
            int point=im_canny.at<uchar>(j,i);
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
    for(int j=0;j<2*rho_max;j++){
        for(int i=0;i<theta_max;i++){
            rhohough.at<uchar>(j,i)=(uchar)hough[j][i];
            if(hough[j][i]>70) {
                double rho=j-rho_max;  
                double theta=i*M_PI/180; 
                double a,b;
                if(abs(sin(theta))>=0.00001){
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
