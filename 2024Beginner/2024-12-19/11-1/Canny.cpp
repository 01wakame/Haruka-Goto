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

    cv::Mat im_canny(h,w,CV_8UC1);
    
    Canny(im_in,im_canny,50,150);

    cv::Mat im_color(h,w,CV_8UC3);
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int color=im_canny.at<uchar>(j,i);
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



    cv::Mat rhohough(2*rho_max,theta_max,CV_8UC1);
    for (int r = 0; r < 2 * rho_max; r++){
        for (int t = 0; t < theta_max; t++){
            rhohough.at<uchar>(r, t) = 255-hough[r][t];
        }
    }

    cv::imwrite("result/11-1/11-1c-rhotheta.bmp", rhohough);

    for(int j=0;j<2*rho_max;j++){
        for(int i=0;i<theta_max;i++){
            if(hough[j][i]>40) {
                double rho,theta,a,b;
                rho=j-rho_max;  
                theta=i*M_PI/180; 
                a=-cos(theta)/sin(theta);
                b=rho/sin(theta);  

                bool check=false;
                int before=-1;
                for(int x=0;x<w;x++){
                    int y=(int)(a*x+b+0.5);
                    if(y<0||y>h) continue;
                    
                    if(!check){
                        im_color.at<cv::Vec3b>(y,x)=(255,0,0);
                        check=true;
                    }
                    else{
                    if(before<y){
                        for(int n=before;n<y;n++){
                            im_color.at<cv::Vec3b>(h-n,x)=(255,0,0);
                        }
                    }else if(before>y){
                        for(int n=before;n>y;n--){
                            im_color.at<cv::Vec3b>(h-n,x)=(255,0,0);
                        }
                    }
                    }
                    before=y;
                }
            
            }

                
        }
    }

    char name[100];
    sprintf(name, "result/11-1/11-1c-kadai1.bmp");
    cv::imwrite(name, im_color);
    


    return 0;
}
