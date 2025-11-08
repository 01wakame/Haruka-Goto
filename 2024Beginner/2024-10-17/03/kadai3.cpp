#include <stdio.h>
#include <opencv2/opencv.hpp>

/*コムソートを行う関数*/
void CombSortInt11(int data[],int Ndata);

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


   //----- image processing ----
   //cv::Mat im_out = im_in.clone();

    int a[w*h],n=0;
    for(int i=0;i<w;i++){
        for(int j=0;j<h;j++){
            a[n++]=im_in.at<uchar>(j,i);
        }
    }

    CombSortInt11(a,w*h);

    printf("median=%d\n",a[w*h/2]);

   //cv::imwrite( "Woman_deformed.bmp", im_out );
    
  
    return 0;
}

/*コムソートを行う関数*/
void CombSortInt11(int data[],int Ndata){
    int gap=Ndata;
    bool swap=false;
    while(gap>1||swap){
        if(gap>1){
            gap=(int)((double)gap/1.3);
        }
        swap=false;
        for(int i=0;i<(Ndata-gap);i++){
            if(data[i]>data[i+gap]){
                int temp=data[i];
                data[i]=data[i+gap];
                data[i+gap]=temp;
                swap=true;
            }
        }
    }
}