#include <stdio.h>
#include <opencv2/opencv.hpp>
//labeling

#define FG 255 // intensity of foreground object 
#define BG 0   // intensity of background 

#define Repetition 1 //closing，openingの繰り返し回数

void Average(int* a,int start,int end,double *ave,double *count);

int Threshold(int *hist);

void Thresholding(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int th);

void Expansion_Contraction(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int target_value,int default_value);

void labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out);

void more_labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out);

void make_lookuptable(int j, int i, cv::Mat *im_in, cv::Mat *im_out, int lookup[]);

void update_label(cv::Mat *im_in, cv::Mat *im_out,int h,int w,int lookup[]);

void ColorLabeling(cv::Mat *im_label, cv::Mat *im_color);

int new_label=1;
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
    
   // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in );
    cv::waitKey(0);

    cv::Mat im_binarized(h,w,CV_8UC1);

    //頻度値の計算
    int hist[256]={0};   
    for( int j=0 ; j<h ; j++ ){
        for( int i=0 ; i<w ; i++ ){
            int n = im_in.at<uchar>(j,i);
            hist[n]++;
        }
    }
    
    //閾値計算
    int th=Threshold(hist);

    //二値化処理
    Thresholding(&im_in,&im_binarized,h,w,th);

    cv::Mat im_temp=im_binarized.clone();
    cv::Mat im_noise_removal=im_binarized.clone();

    //closing
    for(int i=0;i<Repetition;i++) Expansion_Contraction(&im_temp,&im_noise_removal,h,w,BG,FG);
    for(int i=0;i<Repetition;i++) Expansion_Contraction(&im_temp,&im_noise_removal,h,w,FG,BG);
    //opening
    for(int i=0;i<Repetition;i++) Expansion_Contraction(&im_temp,&im_noise_removal,h,w,FG,BG);
    for(int i=0;i<Repetition;i++) Expansion_Contraction(&im_temp,&im_noise_removal,h,w,BG,FG);

    cv::Mat im_label=im_noise_removal.clone();;
    labeling(h,w,&im_noise_removal,&im_label);
    int max=new_label;
    cv::Mat im_new_label=im_label.clone();;
    more_labeling(h,w,&im_label,&im_new_label);

    //printf("%d",max);
    cv::Mat im_color(h, w, CV_8UC3); 
    ColorLabeling(&im_new_label, &im_color);


    cv::imwrite( "result/09labeling/im_noise_removal.bmp", im_noise_removal );
    cv::imwrite( "result/09labeling/spiral-labeling.bmp", im_color );

    return 0;
}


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
            if(value>=th)im_out->at<uchar>(j,i)=FG;
            else im_out->at<uchar>(j,i)=BG;
        }
    }
}

/*  膨張・収縮処理
    target_value　BG→膨張処理　FG→収縮処理  */
void Expansion_Contraction(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int target_value,int default_value){ 
    for(int j=1;j<h-1;j++){
        for(int i=1;i<w-1;i++){
            if(im_in->at<uchar>(j,i)==default_value){
                for(int n=-1;n<=1;n++){
                    for(int m=-1;m<=1;m++){
                        if(im_in->at<uchar>(j+n,i+m)==target_value){
                            im_out->at<uchar>(j,i)=target_value;
                        }
                    }
                }
            }
        }
    }
    *im_in=im_out->clone();
}

/*ラベリング*/
void labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out){
    int lookup[h*w],label[h][w];
    int n=h*w,l=1;

    for(int i = 0; i < n; i++){
        lookup[i]=i;
    }
    
    for(int j = 0; j < h; j++){
        for(int i = 0; i < w; i++){
            if(im_in->at<uchar>(j,i) == BG) {
                make_lookuptable(j, i, im_in, im_out, lookup);
            }
        }
    }
    
    cv::Mat im_update=im_out->clone();
    update_label(im_out,&im_update,h,w,lookup);
    *im_out=im_update.clone();
}

void more_labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out){
    int lookup[h*w];
    int n=h*w,l=1;

    for(int i = 0; i < n; i++){
        lookup[i]=i;
    }
    
    new_label=1;
    for(int j = 0; j < h; j++){
        for(int i = 0; i < w; i++){
            if(im_in->at<uchar>(j,i) != FG) {
                new_label=1;
                make_lookuptable(j, i, im_in, im_out, lookup);
            }
        }
    }
    printf("%d",new_label);
    cv::Mat im_update=im_out->clone();
    update_label(im_out,&im_update,h,w,lookup);
    *im_out=im_update.clone();
}

//lookuptableの作成
void make_lookuptable(int j, int i, cv::Mat *im_in, cv::Mat *im_out, int lookup[], int &new_label){
    int dx1[4] = {-1, 0, 1, -1}, dy1[4] = {-1, -1, -1, 0};

    int lift_up = (j+dy1[0] >= 0 && i+dx1[0] >= 0) ? im_out->at<uchar>(j+dy1[0], i+dx1[0]) : FG;
    int up      = (j+dy1[1] >= 0) ? im_out->at<uchar>(j+dy1[1], i+dx1[1]) : FG;
    int right_up= (j+dy1[2] >= 0 && i+dx1[2] < im_out->cols) ? im_out->at<uchar>(j+dy1[2], i+dx1[2]) : FG;
    int lift    = (i+dx1[3] >= 0) ? im_out->at<uchar>(j+dy1[3], i+dx1[3]) : FG;

    int point = FG;

    if(lift_up != FG) point = lift_up;
    else if(up != FG) point = up;
    else if(right_up != FG) point = right_up;
    else if(lift != FG) point = lift;
    else { 
        point = new_label; 
        new_label++;
    }

    if(point != lift_up && lift_up != FG) lookup[point] = lift_up;
    if(point != up && up != FG) lookup[point] = up;
    if(point != right_up && right_up != FG) lookup[point] = right_up;
    if(point != lift && lift != FG) lookup[point] = lift;

    im_out->at<uchar>(j,i) = point;
}


//衝突処理
void update_label(cv::Mat *im_in, cv::Mat *im_out,int h,int w,int lookup[]){
    //in→im_label out→update_label
    //int c=0;
    for(int p=new_label;p>0;p--){
        if(lookup[p]!=p){
            for(int j = 0; j < h; j++){
                for(int i = 0; i < w; i++){
                    if(im_in->at<uchar>(j,i)==p){
                        im_in->at<uchar>(j,i)=lookup[p];
                    }
                }
            }
        }
    }
    *im_out=im_in->clone();
}



void ColorLabeling(cv::Mat *im_label, cv::Mat *im_color) {
    printf("%d",new_label);
    uchar r[new_label],g[new_label],b[new_label];
    for (int i = 1; i <= new_label; i++) {
        r[i]=rand() % 256; 
        g[i]=rand() % 256;
        b[i]=rand() % 256;
    }

    // ラベル画像をカラー画像に変換
    for (int j = 0; j < im_label->rows; j++) {
        for (int i = 0; i < im_label->cols; i++) {
            int label = im_label->at<uchar>(j, i);
                im_color->at<cv::Vec3b>(j, i) = cv::Vec3b(b[label],g[label],r[label]);
        }
    }
}