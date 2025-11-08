#include <stdio.h>
#include <opencv2/opencv.hpp>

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
    
    int matrix[256][256]={0};
    
    int theta,d;
    printf("θ(0・45・90・135)=");scanf("%d",&theta);
    printf("d=");scanf("%d",&d);

    int dx[2]={0},dy[2]={0};
    if(theta==0){
        dx[0]=d;dx[1]=-d;
    }
    else if(theta==45){
        dx[0]=d;dx[1]=-d;
        dy[0]=-d;dy[1]=d;
    }
    else if(theta==90){
        dy[0]=d;dy[1]=-d;
    }
    else if(theta==135){
        dx[0]=-d;dx[1]=d;
        dy[0]=-d;dy[1]=d;
    }else{
        return -1;
    }


    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int point = im_in.at<uchar>(j, i);
            for(int k=0;k<2;k++){
                int x = i + dx[k];
                int y = j + dy[k];
                
                if (x >= 0 && x < w && y >= 0 && y < h){
                    int target = im_in.at<uchar>(y, x);
                    matrix[point][target]++;
                }
            }
        }
    }


    cv::Mat im_out(h,w,CV_8UC1);
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int point = im_in.at<uchar>(j, i);
            for(int k=0;k<2;k++){
                int x = i + dx[k];
                int y = j + dy[k];
                
                if (x >= 0 && x < w && y >= 0 && y < h){
                    int target = im_in.at<uchar>(y, x);
                    if(matrix[point][target]>255) matrix[point][target]=255;
                    im_out.at<uchar>(j,i)=255-matrix[point][target];
                }
            }
        }
    }




    
    /*
    FILE *fp;

    char faile[100];
    //sprintf(faile,"result/10/matrix_th=%d_d=%d.txt",theta,d);
    sprintf(faile,"result/10/10kadai1①.txt");
    fp=fopen(faile,"w");
    if(fp==NULL){
        printf("Can not open file\n");
        return -1;
    }
    
    
    for(int j=0;j<256;j++){
        for(int i=0;i<256;i++){
            fprintf(fp,"%3d ",matrix[j][i]);
        }
        fprintf(fp,"\n");
    }

    fclose(fp);
    */


    
    char name[100];
  //  sprintf(name, "result/10/matrix_th=%d_d=%d.bmp",theta, d);
    sprintf(name, "result/10/10kadai1(2)②.bmp");
    cv::imwrite(name, im_out);
    


    return 0;
}