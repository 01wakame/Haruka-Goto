#include <stdio.h>
#include <opencv2/opencv.hpp>
#include<stdlib.h>

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: opencv_sample.exe <Image_Path>\n");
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
    //printf("%d,%d",w,h);
    

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

   FILE *fp,*fp1;

    //fp=fopen("hist.dat","w");
    fp=fopen("Def.dat","w");
    fp1=fopen("Count.dat","w");
    if(fp==NULL||fp1==NULL){
    printf("Can not open file\n");
    return -1;
    }

    int a[256]={0};
    
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int n=im_in.at<uchar>(j,i);
            a[n]++;
        }
    }
    int sum=0;
    for(int i=0;i<256;i++){
        fprintf(fp,"%3d\n ",a[i]);
        fprintf(fp1,"%d\n",i);
        //sum+=a[i];
    }
    //printf("%d\n",sum);

    fclose(fp);
    fclose(fp1);
    return 0;
}