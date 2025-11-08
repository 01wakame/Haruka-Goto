#include <stdio.h>
#include <opencv2/opencv.hpp>
#include<math.h>
/*RGBのMaxを求める*/
int Max(double color[]);

/*RGBのMinを求める*/
int Min(double color[]);

/*RGBからH(色相)を求め，Redを示す範囲の時Cyanに変更する*/
double Hue_calculation(double B,double G,double R,double dif,int max);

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
    cv::Mat im_out = im_in.clone();
   //cv::Mat im_out(height,width,CV_8UC3);


    for(int j=0;j<height;j++){
        for(int i=0;i<width*0.4;i++){
            //RBG各値を保存
            double color[3];
            color[0]=im_in.at<cv::Vec3b>(j,i)[0]/255.0;
            color[1]=im_in.at<cv::Vec3b>(j,i)[1]/255.0;
            color[2]=im_in.at<cv::Vec3b>(j,i)[2]/255.0;

            double max=color[Max(color)];
            double min=color[Min(color)];
            double H=Hue_calculation(color[0],color[1],color[2],max-min,Max(color));

            //HSV逆変換
            int h;
            double Q,T,I,S,P;
            I=max;
            S=(max-min)/max;
            h=floor((3.0/180.0)*H);
            P=I*(1-S);
            Q=I*(1.0-S*((3.0/180.0)*H-(double)h));
            T=I*(1.0-S*(1.0-(3.0/180.0)*H+(double)h));
            Q=Q*255.0;T=T*255.0;I=I*255.0;P=P*255.0;
            
            if(h==0)
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)P,(uchar)T,(uchar)I);
            else if(h==1)
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)P,(uchar)I,(uchar)Q);
            else if(h==2)
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)T,(uchar)I,(uchar)P);
            else if(h==3)
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)I,(uchar)Q,(uchar)P);
            else if(h==4)
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)I,(uchar)P,(uchar)T);
            else
                im_out.at<cv::Vec3b>(j,i)=cv::Vec3b((uchar)Q,(uchar)P,(uchar)T);

                
            //printf("%d %d %d\n",im_out.at<cv::Vec3b>(j,i)[0],im_out.at<cv::Vec3b>(j,i)[1],im_out.at<cv::Vec3b>(j,i)[2]);
        }
    }

    // save image
    cv::imwrite( "Parrots-Cyan.bmp", im_out );
            
    return 0;
}

int Max(double color[]){
    if(color[0]>color[1]&&color[0]>color[2])//max=blue
        return 0;
    else if(color[1]>color[2])//max=green
        return 1;
    else//max=red
        return 2;
}

int Min(double color[]){
    if(color[0]<color[1]&&color[0]<color[2])//min=blue
        return 0;
    else if(color[1]<color[2])//min=green
        return 1;
    else//min=red
        return 2;
}

double Hue_calculation(double B,double G,double R,double dif,int max){
    double H;
    if(max==0)
        H=((R-G)/dif)*60+240;
    else if(max==1)
        H=((B-R)/dif)*60+120;
    else
        H=((G-B)/dif)*60;
    
    if(H<0) 
        H+=360;
    if(H>360) 
        H==0;
    
    if(H>=340||H<=20)
        H=180;
    
    return H;
}



