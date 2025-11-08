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

    //rgb成分を０から1の範囲で保存
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            blue[j][i]=im_in.at<cv::Vec3b>(j,i)[0]/255.0;
            green[j][i]=im_in.at<cv::Vec3b>(j,i)[1]/255.0;
            red[j][i]=im_in.at<cv::Vec3b>(j,i)[2]/255.0;
            //printf("%lf %lf %lf\n",blue[j][i],green[j][i],red[j][i]);
        }
    }

    double min[3]={1,1,1},max[3]={0,0,0};
    size(&max[0],&min[0],blue,width,height);//blueの最大値
    size(&max[1],&min[1],green,width,height);//greenの最大値
    size(&max[2],&min[2],red,width,height);//redの最大値

    //printf("%lf %lf\n %lf %lf\n %lf %lf\n",max[0],min[0],max[1],min[1],max[2],min[2]);

    double I[3]={max[0]-min[0],max[1]-min[1],max[2]-min[2]};
    double S[3]={I[0]/max[0],I[1]/max[1],I[2]/max[2]};
    double P[3]={I[0]*(1.0-S[0]),I[1]*(1.0-S[1]),I[0]*(1.0-S[1])};

    //RGBからHを求める

    double H[height][width];
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            //printf("%lf %lf %lf\n",blue[j][i],green[j][i],red[j][i]);
            int k=max_color(blue[j][i],green[j][i],red[j][i]);
            //printf("%d\n\n",k);
            
           // printf("%d",k);
            H[j][i]=HSI(blue[j][i],green[j][i],red[j][i],I[k],k);
            
            if(H[j][i]>=330||H[j][i]<=30){
                H[j][i]=180;     
            }
            //printf("%lf\n",H[j][i]);
        }
    }

    double pi3=3.0/180.0;
    for(int j=0;j<height;j++){
        for(int i=0;i<width;i++){
            int k=max_color(blue[j][i],green[j][i],red[j][i]);

            int h=floor(pi3*H[j][i]);
            double Q=I[k]*(1.0-S[k]*(pi3*H[j][i]-(double)h));
            double T=I[k]*(1.0-S[k]*(1.0-pi3*H[j][i]+(double)h));
            

            if(h==0){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)I[k]*255,(int)T*255,(int)P[k]*255);
            }else if(h==1){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)Q*255,(int)I[k]*255,(int)P[k]*255);
            }else if(h==2){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)P[k]*255,(int)I[k]*255,(int)T*255);
            }else if(h==3){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)P[k]*255,(int)Q*255,(int)I[k]*255);
            }else if(h==4){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)T*255,(int)P[k]*255,(int)I[k]*255);
            }else if(h==5){
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((int)I[k]*255,(int)P[k]*255,(int)Q*255);
            }else{
                printf("error\n");
                return -1;
            }

        }
    }

    // save image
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
    if(green>=red){
        return 1;
    }
    return 2;
}

double HSI(double blue,double green,double red, double I,int k){
    double H=0.0;
    double pi3=180/3.0;

    if(I==0){
        return H;
    }

    if(k==0){
        H=((red-green)/I)*pi3+(4*pi3);
    }else if(k==1){
        H=((blue-red)/I)*pi3+(2*pi3);
    }else{
        H=((green-blue)/I)*pi3;
    }
    
    if(H<0){ 
        H=H+360;
    }
    if(H>=360){
        H=H-360;
    }

    return H;
}
