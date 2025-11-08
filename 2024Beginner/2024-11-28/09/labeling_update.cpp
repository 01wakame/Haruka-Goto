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

void labeling(cv::Mat *im_in,cv::Mat *im_out,int h,int w);

void ColorLabeling(cv::Mat *im_label, cv::Mat *im_color);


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
    
    

    labeling(&im_noise_removal,&im_temp,h,w);

    cv::Mat im_color(h, w, CV_8UC3); 
    ColorLabeling(&im_temp, &im_color);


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
void labeling(cv::Mat *im_in,cv::Mat *im_out,int h,int w){
    int label[h][w],lookup[h*w];

    //画像情報を配列に保存しラベル化する
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_in->at<uchar>(j,i)==BG){
                label[j][i]=1;//前景→label=1
            }else{
                label[j][i]=0;//背景→label=0
            }
        }
    }

    for(int i=0;i<h*w;i++)  lookup[i]=i;
    
    //注目画素からみて「左上・上・右上・左」を探索。その時にlookupテーブルも更新
    int dx1[4] = {-1, 0, 1, -1}, dy1[4] = {-1, -1, -1, 0},num=2,point;
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(label[j][i]==1){
                bool check=false;
                for(int c=0;c<4;c++){
                    if(j+dy1[c]>=0&&i+dx1[c]>=0&&j+dy1[c]<=h&&i+dx1[c]<=w){
                        if(label[j+dy1[c]][i+dx1[c]]>1&&check==false){
                            label[j][i]=label[j+dy1[c]][i+dx1[c]];
                            point=label[j][i];
                            check=true;
                        }
                        else if(label[j+dy1[c]][i+dx1[c]]>1){
                            if(point>label[j+dy1[c]][i+dx1[c]]){
                                lookup[point]=label[j+dy1[c]][i+dx1[c]];
                                point=label[j+dy1[c]][i+dx1[c]];
                            }
                            if(point<label[j+dy1[c]][i+dx1[c]]){
                                lookup[label[j+dy1[c]][i+dx1[c]]]=point;
                            }
                        }

                    if(check==false){
                        label[j][i]=num;
                        num++;
                        }
                    }
                }
            }
        }
    }

    //lookupテーブルを利用してラベルを更新
    for(int j=0; j<h; j++){
        for(int i=0; i<w; i++){
            if(label[j][i] > 1){
                label[j][i] = lookup[label[j][i]];
            }
        }
    }

    
    //lookupテーブルの初期化
    for(int i=0;i<h*w;i++)  lookup[i]=i;

    //再びラベリング，逆ラスタスキャン
    int dx2[4] = {1, 0, -1, -1},dy2[4] = {1, 1, 1, 0}; 
    for(int j = h - 1; j >= 0; j--) {
        for(int i = w - 1; i >= 0; i--) {
            if(label[j][i] > 1) {
                bool check = false;
                for(int c = 0; c < 4; c++) {
                    if(j + dy2[c] >= 0 && i + dx2[c] >= 0 && j + dy2[c] < h && i + dx2[c] < w) {
                        if(label[j + dy2[c]][i + dx2[c]] > 1 && !check) {
                            label[j][i] = label[j + dy2[c]][i + dx2[c]];
                            point = label[j][i];
                            check = true;
                        } else if(label[j + dy2[c]][i + dx2[c]] > 1) {
                            if(point > label[j + dy2[c]][i + dx2[c]]) {
                                lookup[point] = label[j + dy2[c]][i + dx2[c]];
                                point = label[j + dy2[c]][i + dx2[c]];
                            }
                            if(point < label[j + dy2[c]][i + dx2[c]]) {
                                lookup[label[j + dy2[c]][i + dx2[c]]] = point;
                            }
                        }
                    }
                }
            }
        }
    }

    //lookupテーブルを利用してラベルを更新
    for(int j=0; j<h; j++){
        for(int i=0; i<w; i++){
            if(label[j][i] > 1){
                label[j][i] = lookup[label[j][i]];
            }
        }
    }

    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            im_out->at<uchar>(j,i)=label[j][i];
        }
    }
}

/*ラベル情報からカラー画像を取得*/
void ColorLabeling(cv::Mat *im_label, cv::Mat *im_color) {
    //printf("%d",new_label);
    int n=1000;
    uchar r[n],g[n],b[n];
    for (int i = 0; i <= n; i++) {
        r[i]=rand() % 256; 
        g[i]=rand() % 256;
        b[i]=rand() % 256;
    }

    for (int j = 0; j < im_label->rows; j++) {
        for (int i = 0; i < im_label->cols; i++) {
            int label = im_label->at<uchar>(j, i);
            if(label==0)im_color->at<cv::Vec3b>(j, i) = cv::Vec3b(0,0,0);
            else im_color->at<cv::Vec3b>(j, i) = cv::Vec3b(b[label],g[label],r[label]);
        }
    }

}
