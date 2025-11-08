#include <stdio.h>
#include <opencv2/opencv.hpp>

void Rotate(int j,int i,double rad,int* n,int* m, int in2_w, int in2_h);

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 2 ){
        printf("usage: 08kadai1.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in = cv::imread( argv[1], 0 );

    
    if ( !im_in.data ){
        printf("No image data \n");
        return -1;
    }

    int in_w=im_in.cols;
    int in_h=im_in.rows;

    int in2[2]={in_w/2,in_h/2};//input center point

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);
    
    double rad;
    int m,n;
    char th[100];

    for(int theta=0;theta<=360;theta+=20){
        rad=theta*(M_PI/180);
        //output image size
        int out_w=abs(in_h*sin(rad))+abs(in_w*cos(rad))+1;
        int out_h=abs(in_h*cos(rad))+abs(in_w*sin(rad))+1;
        cv::Mat im_out(out_h,out_w,CV_8UC1);

        int out2[2]={out_w/2,out_h/2};//output center point

        for(int j=0;j<out_h;j++){
            for(int i=0;i<out_w;i++){
                //jとiを画像中心を原点(0,0)とする画像系に変換し関数に代入
                Rotate(j-(out2[1]),i-(out2[0]),rad,&n,&m,in2[0], in2[1]);

                //指示された[n][m]がinput画像内に存在する座標点か判定→無かったら0(黒)に塗りつぶす
                if(n>=0&&n<in_h&&m>=0&&m<in_w){
                    im_out.at<uchar>(j,i)=im_in.at<uchar>(n,m);
                }else{
                    im_out.at<uchar>(j,i)=0;
                }

            }
        }

        //save image
        sprintf(th,"result/08kadai1/kadai1_result_%d.bmp",theta);
        cv::imwrite( th,im_out ); 
    }

    //----- image processing ----
    cv::Mat im_out = im_in.clone();

    //cv::imwrite( "out.bmp", im_out );

    return 0;
}

void Rotate(int j,int i,double rad,int* n,int* m,int in2_w, int in2_h){
    //rotation matrix
    double R[2][2]={{cos(rad),-sin(rad)},{sin(rad),cos(rad)}};
    *n=j*R[0][0]+i*R[0][1];//output center point
    *m=j*R[1][0]+i*R[1][1];

    //nearest neighbor→0.5を加算してfloor関数を使うことで切り捨て
    //input center pointを加算することで画像座標系に変換
    *n = floor(*n+in2_h+0.5);
    *m = floor(*m+in2_w+0.5);

}