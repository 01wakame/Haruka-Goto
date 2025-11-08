#include <stdio.h>
#include <opencv2/opencv.hpp>
//labeling

#define FG 255 // intensity of foreground object 
#define BG 0   // intensity of background 

void Average(int* a,int start,int end,double *ave,double *count);

int Expansion_Contraction(int j,int i,cv::Mat *im_in,int target_value,int default_value);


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

    cv::Mat im_binarized(h,w,CV_8UC1);

    //頻度値の計算
    int hist[256]={0};   
    int sumsum=0;
    for( int j=0 ; j<h ; j++ ){
        for( int i=0 ; i<w ; i++ ){
            int n = im_in.at<uchar>(j,i);
            hist[n]++;
        }
    }
    
    //閾値計算
    int th;
    double max=0.0,shigmab,m;
    for(int i=0;i<=255;i++){
        double m1,m2;
        double w1=0.0,w2=0.0;
        Average(hist,0,i,&m1,&w1);
        Average(hist,i+1,255,&m2,&w2);
        m=m1-m2;
        shigmab=w1*w2*(m*m);

        if(shigmab>max){ 
            max=shigmab;
            th=i;
        }
    }

    //二値化処理
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int value=im_in.at<uchar>(j,i);
            if(value>=th) im_binarized.at<uchar>(j,i)=FG;
            else im_binarized.at<uchar>(j,i)=BG;
        }
    }

    cv::Mat im_noise_removal=im_binarized.clone();;

    int expansion;
    int c;
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_binarized.at<uchar>(j,i)==FG){
                expansion=Expansion_Contraction(j,i,&im_binarized,BG,FG);
                im_noise_removal.at<uchar>(j,i)=expansion;
                printf("%d\n",expansion);
            }else{
                im_noise_removal.at<uchar>(j,i)=BG;
            }
        }
    }

    

//printf("%d",c);



    cv::imwrite( "result/09labeling/spiral-labeling.bmp", im_noise_removal );

    return 0;
}


/*
平均値・画素値を計算する
*/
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

/*
膨張・収縮処理
*/
int Expansion_Contraction(int j,int i,cv::Mat *im_in,int target_value,int default_value){
    for(int n=-1;n<=1;n++){
        for(int m=-1;m<=1;m++){
            if(im_in->at<uchar>(j+n,i+m)==target_value){
                    return target_value;
            }
        }
    }
    return default_value;
}

void Expansion(cv::Mat *im_in,cv::Mat *im_out,int h,int w){
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_in->at<uchar>(j,i)==FG){
                im_out->at<uchar>(j,i)=Expansion_Contraction(j,i,im_in,BG,FG);;
            }else{
                im_out->at<uchar>(j,i)=BG;
            }
        }
    }
}

void Contraction(cv::Mat *im_in,cv::Mat *im_out,int h,int w){
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_in->at<uchar>(j,i)==BG){
                im_out->at<uchar>(j,i)=Expansion_Contraction(j,i,im_in,FG,BG);;
            }else{
                im_out->at<uchar>(j,i)=FG;
            }
        }
    }
}

void Expansionnnnnn(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int target_value,int default_value){ 
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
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


/*
二値化
*/
void Thresholding(cv::Mat *im_in,cv::Mat *im_out,int h,int w,int th){
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            int value=im_in->at<uchar>(j,i);
            if(value>=th)im_out->at<uchar>(j,i)=FG;
            else im_out->at<uchar>(j,i)=BG;
        }
    }
}

/*
閾値計算
*/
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


//out画像はカラー
/*
・out画像はカラー
・探索は注目画素から「左上(j-1,i-1)・上(j-1,i)・右上(j-1,i+1)・左(j,i-1)」
*/
#define FG 255 // intensity of foreground object 
#define BG 0   // intensity of backgr
void labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out){
    cv::Mat im_labeling(h,w,CV_8UC3);
    cv::Mat temp=im_in->clone();
    int lookup[1000][2];
    int dx[4]={-1,0,1,-1},dy[4]={-1,-1,-1,0};
    int n=1000,l=0,y=0;
    for(int i=0;i<n;i++){
        lookup[i][0]=i;
        lookup[i][1]=0;
    }

    //ラベル付ける→ラスタスキャン
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_in->at<uchar>(j,i)==BG){//注目画素が黒の時
                int look=0,c=0;
                for(int n=-1;c<4;n++){//左上(j-1,i-1)・上(j-1,i)・右上(j-1,i+1)・左(j,i-1)の4回探索
                    for(int m=-1;c<4;m++){
                        if(temp.at<uchar>(j+n,i+m)!=FG){//探索画素に白以外があったとき
                            if(look==0){//周りの画素から初めて白以外を見つけた
                                look=temp.at<uchar>(j+n,i+m);
                                temp.at<uchar>(j,i)=look;
                            }else{//もうすでに1回以上見つけてる
                                if(look<temp.at<uchar>(j+n,i+m)){//今回見つけたやつより前に見つけたやつの方が小さい時
                                    lookup[temp.at<uchar>(j+n,i+m)][1]=look;//lookup[今回見つけた数字][1]＝前回み付けたやつでlookupを保存
                                }
                                else//前見つけたやつより今回の数字の方が小さい時
                                {
                                    lookup[look][1]=temp.at<uchar>(j+n,i+m);
                                    look=temp.at<uchar>(j+n,i+m);//lookの値を更新
                                    temp.at<uchar>(j,i)=look;//新しいlookを代入
                                }

                            }
                        }
                    }
                }
                //何も見つけられなかったとき
                if(temp.at<uchar>(j,i)==BG){
                    temp.at<uchar>(j,i)=lookup[l][0];
                    l++;
                }
            }
        }
    }

    //逆ラスタスキャン
    for(int j=h-1;j>0;j++){
        for(int i=w-1;i>0;i++){
            if(temp.at<uchar>(j,i)!=FG){
                for(int n=-1;c<4;n++){//左上(j-1,i-1)・上(j-1,i)・右上(j-1,i+1)・左(j,i-1)の4回探索
                    for(int m=-1;c<4;m++){

                }
                }
            }
        }
    }
}


#define FG 255 // intensity of foreground object 
#define BG 0   // intensity of backgr
void labeling(int h,int w,cv::Mat *im_in,cv::Mat *im_out){
    cv::Mat im_labeling(h,w,CV_8UC3);
    cv::Mat temp=im_in->clone();
    int lookup[h*w][2];
    int dx1[4]={-1,0,1,-1},dy1[4]={-1,-1,-1,0};
    int n=h*w,l=1,y=0;
    for(int i=0;i<n;i++){
        lookup[i][0]=i;
        lookup[i][1]=i;
    }
    for(int j=0;j<h;j++){
        for(int i=0;i<w;i++){
            if(im_in->at<uchar>(j,i)==BG){//注目画素が黒の時
                int look=0,c=0;
                    for(int d=0;d<4;d++){
                        if(temp.at<uchar>(j+dy1[d],i+dx1[d])!=FG){//探索画素に白以外があったとき
                            if(look==0){//周りの画素から初めて白以外を見つけた
                                look=temp.at<uchar>(j+dy1[d],i+dx1[d]);
                                temp.at<uchar>(j,i)=look;
                            }else{//もうすでに1回以上見つけてる
                                if(look<temp.at<uchar>(j+dy1[d],i+dx1[d])){//今回見つけたやつより前に見つけたやつの方が小さい時
                                    lookup[temp.at<uchar>(j+dy1[d],i+dx1[d])][1]=look;//lookup[今回見つけた数字][1]＝前回み付けたやつでlookupを保存
                                }
                                else//前見つけたやつより今回の数字の方が小さい時
                                {
                                    lookup[look][1]=temp.at<uchar>(j+dy1[d],i+dx1[d]);
                                    look=temp.at<uchar>(j+dy1[d],i+dx1[d]);//lookの値を更新
                                    temp.at<uchar>(j,i)=look;//新しいlookを代入
                                }

                            }
                        }
                    }
                if(temp.at<uchar>(j,i)==BG){
                    temp.at<uchar>(j,i)=lookup[l][0];
                    l++;
                }
            }
        }
    }
    
    int dx2[4]={1,-1,0,1};int dy2[4]={0,1,1,1};

     //逆ラスタスキャン
    int check;
    for(int j=h-1;j>0;j--){
        for(int i=w-1;i>0;i--){
            if(temp.at<uchar>(j,i)!=FG){
                for(int d=0;d<4;d++){
                    if(temp.at<uchar>(j+dy2[d],i+dx2[d])!=FG){
                        check=temp.at<uchar>(j+dy2[d],i+dx2[d]);
                        if(check<temp.at<uchar>(j,i)){
                            lookup[temp.at<uchar>(j,i)][1]=check;
                        }
                    }
                }
            }
        }
    }
}


int aaa(int *dx,int *dy,int j,int i,cv::Mat *im_in){
    for(int d=0;d<4;d++){
        
    }
}