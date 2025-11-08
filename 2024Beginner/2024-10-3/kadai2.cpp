#include <stdio.h>
#include <opencv2/opencv.hpp>

int main(int argc, char** argv )
{
    // get arguments
    if ( argc != 3 ){
        printf("usage: opencv_sample.exe <Image_Path>\n");
        return -1;
    }

    // read image
    cv::Mat im_in1 = cv::imread( argv[1], 0 );
    cv::Mat im_in2 = cv::imread( argv[2], 0 );
    
    if ( !im_in1.data ||!im_in2.data){
        printf("No image data \n");
        return -1;
    }

    // show image
    cv::namedWindow("Display Image", cv::WINDOW_AUTOSIZE );
    imshow("Display Image", im_in1 );
    imshow("Display Image", im_in2 );
    cv::waitKey(0);

    //----- image processing ----
     cv::Mat im_out = im_in2.clone();
    

int i,j;
for(i=0;i<255;i++)
{
    for(j=0;j<255;j++)
    {
        if(i<255/2)
        {
            im_out.at<uchar>(j,i)=im_in1.at<uchar>(j,i);
            }
            else
            {
                im_out.at<uchar>(j,i)=im_in2.at<uchar>(j,i);
                }
    }
}

    // save image
    cv::imwrite( "out.bmp", im_out );

    return 0;
}