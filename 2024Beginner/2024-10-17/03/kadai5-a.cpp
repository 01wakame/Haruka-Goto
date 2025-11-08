#include <stdio.h>
#include <opencv2/opencv.hpp>
#include<math.h>

void size(double *max,double *min,double color[256][256],int width,int height);
int max_color(double blue,double green,double red);
double HSI(double blue,double green,double red, double I,int k);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: opencv_sample.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 1 );
    if ( !im_in.data ){
        printf("No image data \n");
        return -1;
    }

    //画像サイスの測定
    int width=256;
    int height=256;
    //printf("%d,%d",w,h);
    

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);


   //----- image processing ----
   //cv::Mat im_out = im_in.clone();
    cv::Mat im_out(height,width,CV_8UC3);


    double red[256][256],green[256][256],blue[256][256];
    int k[256][256];

    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            blue[j][i]=im_in.at<cv::Vec3b>(j,i)[0]/255.0;
            green[j][i]=im_in.at<cv::Vec3b>(j,i)[1]/255.0;
            red[j][i]=im_in.at<cv::Vec3b>(j,i)[2]/255.0;
        }
    }

    double min[3]={1,1,1},max[3]={0,0,0};
    size(&max[0],&min[0],blue,width,height);//blueの最大値
    size(&max[1],&min[1],green,width,height);//greenの最大値
    size(&max[2],&min[2],red,width,height);//redの最大値
    //printf("%lf %lf\n %lf %lf\n %lf %lf\n",max[0],min[0],max[1],min[1],max[2],min[2]);

    double I[3]={max[0]-min[0],max[1]-min[1],max[2]-min[2]};
    double S[3]={I[0]/max[0],I[1]/max[1],I[2]/max[2]};
    double P[3]={I[0]*(1.0-S[0]),I[1]*(1.0-S[1]),I[2]*(1.0-S[2])};
    //printf("%lf %lf\n %lf %lf\n %lf %lf\n",P[0],S[0],P[1],S[1],P[2],S[2]);

    double H[height][width];
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            //printf("%lf %lf %lf\n",blue[j][i],green[j][i],red[j][i]);
            int k=max_color(blue[j][i],green[j][i],red[j][i]);
            //printf("%d",k);
            H[j][i]=HSI(blue[j][i],green[j][i],red[j][i],I[k],k);
            //printf("%lf\n",H[j][i]);
            if(H[j][i]>=330||H[j][i]<=30){
                H[j][i]=180;     
            }
            //printf("%.2lf  ",H[j][i]);
        }
    }

    double p=3.0/180.0;
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            int k=max_color(blue[j][i],green[j][i],red[j][i]);

            int h=floor(p*H[j][i]);
           //printf("%d",h);
            double Q=I[k]*(1.0-S[k]*(p*H[j][i]-(double)h));
            printf("%lf\n",Q);
            double T=I[k]*(1.0-S[k]*(1.0-p*H[j][i]+(double)h));
            //printf("%lf\n",T*255);
            //printf("%lf\n",I[k]*255);

            if(h==0){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)P[k]*255,(int)T*255,(int)I[k]*255);
            }else if(h==1){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)P[k]*255,(uchar)I[k]*255,(uchar)Q*255);
            }else if(h==2){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)T*255,(uchar)I[k]*255,(uchar)P[k]*255);
            }else if(h==3){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)I[k]*255,(uchar)Q*255,(uchar)P[k]*255);
            }else if(h==4){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)I[k]*255,(uchar)P[k]*255,(uchar)T*255);
            }else if(h==5){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)Q*255,(uchar)P[k]*255,(uchar)I[k]*255);
            }else{
                printf("error\n");
                return -1;
            }
            //printf("%d %d %d\n",im_out.at<cv::Vec3b>(j,i)[0],im_out.at<cv::Vec3b>(j,i)[1],im_out.at<cv::Vec3b>(j,i)[2]);
        }
    }

    cv::imwrite( "Parrots-Cyan.bmp", im_out );

    return 0; 
}

void size(double *max,double *min,double color[256][256],int width,int height){
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            if(color[j][i]>*max){
                *max=color[j][i];
            }
            if(color[j][i]<*min){
                *min=color[j][i];
            }
        }
    }
}

int max_color(double blue,double green,double red){
    if(blue>=red&&blue>=green){
        return 0;
    }
    else if(green>=red){
        return 1;
    }
    return 2;
}

double HSI(double blue,double green,double red, double I,int k){
    double H=0.0;
    if(I==0)
        return H;

    if(k==0)
        H=((red*255.0-green*255.0)/I)*60+240;
    else if(k==1)
        H=((blue*255.0-red*255.0)/I)*60+120;
    else
        H=((green*255.0-blue*255.0)/I)*60;
    
    
    if(H<0) H=H+360; 
    if(H>=360) H=H-360;
    return H;
}

    