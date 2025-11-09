#include"integration.hpp"
#include"staff_struct.hpp"
#include"matching.hpp"

// ============================↓↓↓編集可能↓↓↓========================== //
#include"luts.hpp"


// --------------------------------------- プログラム内容 --------------------------------------- //

Point matching(unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W])
{

    // 共通の変数
    Point out_point;                                                                // 検出位置

    // 変数初期化
    out_point.x = out_point.y = 0;

    // パターン1のとき（チョコレート）
    if( TMP_SIZE_H == 120 )
    {
        // =====マッチング====== //
        out_point = P1_SSAD(input,temp);
    }
    //パターン2のとき（動物）
    else if( TMP_SIZE_H == 150 )
    {
        /* ----------------------パターン2で使う変数一覧 -----------------------*/ 

        static unsigned int hist_b[256];                                            // 青チャンネルの画素値のヒストグラム
        static unsigned int hist_r[256];                                            // 赤チャンネルの画素値のヒストグラム
        static unsigned char hist_b_number[256];                                    // hist_bの配列番号保存用
        static unsigned char hist_r_number[256];                                    // hist_rの配列番号保存用
        static unsigned char max2_pixel_b;                                          // 青チャンネルの2番目の最頻値(前景の最頻値)
        static unsigned char max2_pixel_r;                                          // 赤チャンネルの2番目の最頻値(前景の最頻値)

        static unsigned int temp_representative_point_count_list[P2_THETA_SIZE];    // 回転テンプレート画像(2値画像)の代表点の数 格納用
        Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS];                    // 回転テンプレート画像(2値画像)の代表点の座標 格納用
        static bool p2_preprocessing_judge = false;                                 // テンプレートの前処理実行判定 格納用（true:実行済み　false:未実行）

        bool input_binary[INPUT_SIZE_H][INPUT_SIZE_W];                              // 入力画像の2値画像

        /*  ------------------------------前処理------------------------------  */ 

        // パターン3の初回実行のみ，テンプレート画像の前処理を行う
        if( p2_preprocessing_judge == false ) 
        {
            // 変数の初期化
            P2_init(&max2_pixel_b, &max2_pixel_r, temp,temp_point_list);
            
            // テンプレート画像（青チャンネル,赤チャンネル）のヒストグラムを画素数を削減（ダウンサンプリング）しつつ作成する
            P2_make_hist(temp, hist_b, hist_r, hist_b_number, hist_r_number);

            // ヒストグラムから前景の最頻値を求める
            P2_find_mode(hist_b, hist_r, hist_b_number, hist_r_number, &max2_pixel_b, &max2_pixel_r);

            // テンプレートリストの2値化（前景の最頻値とそれ以外で分ける）
            P2_make_binary_rotation_template(temp, &max2_pixel_b, &max2_pixel_r, temp_representative_point_count_list,temp_point_list);

            // テンプレートの前処理　実行判定切り替え
            p2_preprocessing_judge = true;
        }
        
        // 入力画像の2値化（前景の最頻値とそれ以外で分ける）
        P2_make_input_binary(input, input_binary, &max2_pixel_b, &max2_pixel_r);

        /*  ------------------------------マッチング------------------------------  */ 

        // =====マッチング====== /
        out_point=P2_matching(input_binary,temp_representative_point_count_list,temp_point_list);
    }
    // パターン3のとき(タロットカード)
    else if( TMP_SIZE_H == 156 )
    {
        /* ----------------------パターン3で使う変数一覧 -----------------------*/ 
        int i,j;                                                                            // カウンタ

        static unsigned char temp_green_list[P3_THETA_SIZE][TMP_SIZE_H][TMP_SIZE_W];        // テンプレートの回転画像（緑チャンネルのみ） 格納用
        static int temp_feature_count_list[P3_THETA_SIZE];                                  // テンプレート回転画像の特徴点個数　格納用
        static Point temp_feature_list[P3_THETA_SIZE][P3_MATCH_POINTS];                     // テンプレート画像の特徴点の位置座標　格納用
        static bool p3_preprocessing_judge = false;                                         // テンプレートの前処理実行判定 格納用（true:実行済み　false:未実行）

        unsigned char input_green[INPUT_SIZE_H][INPUT_SIZE_W];                              // 入力画像（緑チャンネルのみ） 格納用
        bool input_feature[INPUT_SIZE_H][INPUT_SIZE_W];                                     // 入力画像の特徴点の位置座標　格納用

        /*  ------------------------------前処理------------------------------  */ 

        // =====テンプレートの前処理===== //

        // パターン3の初回実行のみ，テンプレート画像の前処理を行う
        if( p3_preprocessing_judge == false ) 
        {
            // 緑チャンネルでテンプレートのグレースケール画像作成
            for( j=0; j<TMP_SIZE_H; j++ )
            {
                for( i=0; i<TMP_SIZE_W; i++ )
                {
                    temp_green_list[45][j][i]=temp[1][j][i];
                }
            }

            // テンプレート画像（グレースケール）の回転画像を作成
            P3_make_temp_list(temp_green_list);

            // 回転テンプレートの特徴点を生成
            P3_make_temp_feature_point(temp_green_list,temp_feature_count_list,temp_feature_list);

            // テンプレートの前処理　実行判定切り替え
            p3_preprocessing_judge = true;
        }

        // =====入力画像の前処理 =====//

        // グレースケール画像作成
        for( j=0; j<INPUT_SIZE_H; j++ )
        {
            for( i=0; i<INPUT_SIZE_W; i++ )
            {
                input_green[j][i]=input[1][j][i];
            }
        }

        // 入力画像の特徴点を生成
        P3_make_input_feature_point(input_green,input_feature);

        /*  ------------------------------マッチング------------------------------  */ 

        // =====マッチング====== /
        out_point=P3_matching(temp_feature_list,temp_feature_count_list,input_feature);

    }
    // それ以外のテンプレートサイズが入力された場合，エラーを表示
    else 
    {
        printf("Not the correct image size\n");
    }


    return out_point;
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：回転テンプレート画像（パターン3）の作成
// 引数；回転テンプレート画像のグレースケール画像を格納する配列
// 戻り値：なし
Point P1_SSAD( unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W] )
{
    int i, j, k; // カウンター
    Point match_point; // 出力座標
    unsigned int P1_loss;  // 誤差保存用
    

    // 領域指定のテンプレートマッチング → 最大 12 回のマッチングを行う
    for( j = 0 ; j < J_MAX ; j += TMP_SIZE_H )
    {
        for( i = 0 ; i < I_MAX ; i += TMP_SIZE_W )
        {
            // lossの初期化
            P1_loss = 0 ;
            
            // SSADを改良し、テンプレートサイズの中央地点からテンプレートマッチングを行う（画素は5画素飛ばし）
            for( k = 0 ; k < P1_THRESHOLD ; k += P1_STEP )
            {
                // 相違度計算
                P1_loss += abs( ( input[ 0 ][ j + H ][ i + W + k ] - temp[ 0 ] [ H ][ W + k ] ) );

                // SSAD打ち切りチェック
                if( P1_loss != 0 ) break;
            }

            // マッチング終了チェック
            if( P1_loss == 0 ) break;
        }

        // マッチング終了時に出力座標を格納する
        if( P1_loss == 0 )
        {
            match_point.x = i + W ; 
            match_point.y = j + H ;
            break;
        }
    }

    return match_point;
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：パターン2の変数の初期化
// 引数：テンプレート画像（青チャンネル）の2番目の最頻値を格納する変数，テンプレート画像（赤チャンネル）の2番目の最頻値を格納する変数，テンプレート画像のカラー画像を格納した配列，テンプレート画像（2値画像）の代表点の座標を格納する配列
// 戻り値：なし
void P2_init(unsigned char *max2_pixel_b, unsigned char *max2_pixel_r, unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W],Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS])
{
    // 変数の定義
    int k, l;           // カウンター

    // 初期化
    *max2_pixel_b=0, *max2_pixel_r=0;

    // 配列の格納
    for( l=0; l<P2_THETA_SIZE; l++ )
    {
        for( k=0; k<P2_MAX_REP_POINTS; k++ )
        {
            temp_point_list[l][k].x=0;
            temp_point_list[l][k].y=0;
        }

    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：テンプレート画像（青チャンネル,赤チャンネル）のヒストグラムを画素数を削減（ダウンサンプリング）しつつ作成する
// 引数：回転テンプレート画像のカラー画像を格納した配列，青チャンネルのヒストグラムを格納する配列，赤チャンネルのヒストグラムを格納する配列，青チャンネルのヒストグラムの画素値を格納する配列，赤チャンネルのヒストグラムの画素値を格納する配列
// 戻り値：なし
void P2_make_hist(unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W], unsigned int *hist_b, unsigned int *hist_r, unsigned char *hist_b_number, unsigned char *hist_r_number )
{
    // 変数の定義
    int i, j, k;        // カウンター

    // 配列の初期化
    for( k = 0 ; k < 256 ; k++ )
    {
        hist_b[k] = 0;
        hist_r[k] = 0;
        hist_b_number[ k ] = k;
        hist_r_number[ k ] = k;
    }

    // ダウンサンプリングでラスタスキャンを行う
    for( j = 0 ; j < TMP_SIZE_H ; j += P2_SEARCH_STEP )
    {
        for( i = 0 ; i < TMP_SIZE_W ; i += P2_SEARCH_STEP )
        {
            // ヒストグラム記入
            hist_b[ temp[0][j][i] ]++;  // 青チャンネルのヒストグラムを記入
            hist_r[ temp[2][j][i] ]++;  // 赤チャンネルのヒストグラムを記入
        }
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：ヒストグラムから2番目の最頻値（前景の最頻値）を求める
// 引数：青チャンネルのヒストグラムを格納する配列，赤チャンネルのヒストグラムを格納する配列，青チャンネルのヒストグラムの画素値を格納する配列，赤チャンネルのヒストグラムの画素値を格納する配列，テンプレート画像（青チャンネル）の2番目の最頻値を格納する変数，テンプレート画像（赤チャンネル）の2番目の最頻値を格納する変数
// 戻り値：なし
void P2_find_mode(unsigned int *hist_b, unsigned int *hist_r, unsigned char *hist_b_number, unsigned char *hist_r_number, unsigned char *max2_pixel_b, unsigned char *max2_pixel_r)
{
    // 変数定義
    int i;                          // カウンター
    unsigned int max1_b, max2_b;    //  青チャンネルの最頻値，2番目の最頻値
    unsigned int max1_r, max2_r;    //  赤チャンネルの最頻値，2番目の最頻値
    unsigned char max1_pixel_b;     //  青チャンネルの最頻値の画素値
    unsigned char max1_pixel_r;     //  赤チャンネルの最頻値の画素値

    // 初期化
    max1_b=0, max2_b=0, max1_r=0, max2_r=0, max1_pixel_b=0, max1_pixel_r=0;
    
    for ( i = 0; i < 256; i++ ) 
    {   
        // 青チャンネルの前景の最頻値を求める
        if (hist_b[i] > max1_b)
        {
            max2_b = max1_b;                    // 青チャンネルの2番目の最頻値を更新
            *max2_pixel_b = max1_pixel_b;       // 青チャンネルの2番目の最頻値の画素値を更新

            max1_b = hist_b[i];                 // 青チャンネルの1番目の最頻値を更新
            max1_pixel_b = hist_b_number[i];    // 青チャンネルの1番目の最頻値の画素値を更新
        }
        else if (hist_b[i] > max2_b) 
        {
            max2_b = hist_b[i];                 // 青チャンネルの2番目の最頻値を更新
            *max2_pixel_b = hist_b_number[i];   // 青チャンネルの2番目の最頻値の画素値を更新
        }   

        // 赤チャンネルの前景の最頻値を求める
        if (hist_r[i] > max1_r)
        {
            max2_r = max1_r;                    // 赤チャンネルの2番目の最頻値を更新
            *max2_pixel_r = max1_pixel_r;       // 赤チャンネルの2番目の最頻値の画素値を更新

            max1_r = hist_r[i];                 // 赤チャンネルの1番目の最頻値を更新
            max1_pixel_r = hist_r_number[i];    // 赤チャンネルの1番目の最頻値の画素値を更新
        }
        else if (hist_r[i] > max2_r)
        {
            max2_r = hist_r[i];                 // 赤チャンネルの2番目の最頻値を更新
            *max2_pixel_r = hist_r_number[i];   // 赤チャンネルの2番目の最頻値の画素値を更新
        }   
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：テンプレートの回転画像の作成
// 引数；テンプレート画像のカラー画像を格納した配列，テンプレート画像（青チャンネル）の2番目の最頻値を格納する変数，テンプレート画像（赤チャンネル）の2番目の最頻値を格納する変数，テンプレート画像（2値画像）の代表点の数を格納する配列，テンプレート画像（2値画像）の代表点の座標を格納する配列
// 戻り値：なし
void P2_make_binary_rotation_template(unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W], unsigned char *max2_pixel_b, unsigned char *max2_pixel_r, 
    unsigned int *temp_representative_point_count_list, Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS])
{
    // 変数の定義
    int i, j, k, l, I, J, K;                //  カウンター
    double inverse_rotation_matrix[2][2];   //  逆回転行列
    int deg;                                //  回転[deg]
    double theta;                           //  回転[rad]

    // バイリニア補間のカウンター
    double x0, y0;
    double xi, yi;
    int x1, x2, y1, y2;
    double dx, dy;
    double val;
    unsigned char pixel11[2] = {0,0};
    unsigned char pixel12[2] = {0,0};
    unsigned char pixel21[2] = {0,0};
    unsigned char pixel22[2] = {0,0};
    unsigned char color[2] = {0,0};

    int binary_index[TMP_SIZE_H][TMP_SIZE_W];   //  テンプレートの2値画像
    int point_count;                            //　代表点の数
    int index_count;                            //  代表点の配列番号
    int now_pixel;                              //  注目画素（2値画像）

    // 変数の初期化
    x0 = 0, y0 = 0, xi = 0, yi = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0, dx = 0, dy = 0, val = 0, theta = 0, l = 0;

    for( deg = -P2_MAX_DEG ; deg <= P2_MAX_DEG ; deg += P2_THETA_SKIP )
    {
        // 回転なしの場合
        if(deg == 0)
        {
            // 変数の初期化
            point_count = 0;
            index_count = 0;

            // ラスタスキャン
            for( j = 0; j < TMP_SIZE_H ; j++ )
            {
                for( i = 0 ; i < TMP_SIZE_W ; i++ )
                {
                    // 注目画素が前景の最頻値のとき
                    if(binary_index[j][i] == 1)
                    {
                        // 注目画素の状態を格納
                        now_pixel = 1;

                        // 注目画素の8近傍を見る
                        for( J = -1 ; J < 1 ; J++ )
                        {
                            for( I = -1 ; I <= 1 ; I++ )
                            {

                                if(binary_index[j+J][i+I] == 0)
                                {
                                    now_pixel = 0;
                                    binary_index[j][i] = 0;
                                    break;
                                }
                            }
                            if(now_pixel == 0) break;
                        }

                        // 注目画素が前景の最頻値のとき
                        if(now_pixel == 1)
                        {
                            // 2値画像の前景の数を更新
                            point_count++;

                            // 前景の数から代表点を均等に選択
                            if(point_count % P2_DEG_ZERO_POINT_COUNT_SKEP == 0)
                            {
                                // 代表点の座標を格納
                                temp_point_list[l][index_count].x = i;
                                temp_point_list[l][index_count].y = j;

                                // 代表点の数を更新
                                index_count++;
                            }
                        }
                    }
                }
            }

        // 代表点の数を格納
            temp_representative_point_count_list[l] = index_count;

        // 配列番号の更新
            l++;

        // ループを更新
            continue;
        }

        // 回転ありの場合

        // deg → rad 変換
        theta = (double)deg * M_PI / 180.0;

        // 逆回転行列の作成
        inverse_rotation_matrix[0][0] = cos(theta);
        inverse_rotation_matrix[0][1] = sin(theta);
        inverse_rotation_matrix[1][0] = -sin(theta);
        inverse_rotation_matrix[1][1] = cos(theta);

        // 逆変換で回転画像を作成する
        for( j = 0; j < TMP_SIZE_H; j++ )
        {
            for( i = 0; i < TMP_SIZE_W; i++ )
            {
                // 画像の中心を原点にする
                x0 = i - W;
                y0 = j - H;

                // 逆回転行列でテンプレートの元画像の座標を計算
                xi = inverse_rotation_matrix[0][0] * x0 + inverse_rotation_matrix[0][1] * y0;
                yi = inverse_rotation_matrix[1][0] * x0 + inverse_rotation_matrix[1][1] * y0;

                // 元画像座標を元に戻す
                xi += W;
                yi += H;

                // 範囲外のチェック
                if( xi < 0.0 || xi >= TMP_SIZE_W || yi < 0.0 || yi >= TMP_SIZE_H ) 
                {
                    binary_index[j][i] = 0;
                    continue;
                }

                //-------------------------------- バイリニア補間で画素値を補間する---------------------------------------
                x1 = (int)xi;
                y1 = (int)yi;
                x2 = x1 + 1;
                y2 = y1 + 1;

                dx = xi - x1;
                dy = yi - y1;

                // 元画像の周囲画素4つを取得
                for( k = 0 ; k < 2 ; k++ )
                {
                    K=k*2;
                    pixel11[k] = temp[K][y1][x1];
                    pixel12[k] = temp[K][y2][x1];
                    pixel21[k] = temp[K][y1][x2];
                    pixel22[k] = temp[K][y2][x2];
                }

                // バイリニア補間の計算
                for( k = 0; k < 2; k++ )
                {
                    val = (1.0-dx) * (1.0-dy) * pixel11[k] + (1.0-dx) * dy * pixel12[k] + dx * (1.0 - dy) * pixel21[k] + dx * dy * pixel22[k];
                    color[k] = (unsigned char)(val + 0.5);

                }
                //-----------------------------------------------------------------------------------------------------

                if(color[0] == *max2_pixel_b && color[1] == *max2_pixel_r) binary_index[j][i] = 1;
                else binary_index[j][i] = 0;
            }
        }

        // 変数の初期化
        point_count = 0;
        index_count = 0;

        // ラスタスキャン
        for( j = 0; j < TMP_SIZE_H ; j++ )
        {
            for( i = 0 ; i < TMP_SIZE_W ; i++ )
            {
                // 注目画素が前景の最頻値のとき
                if(binary_index[j][i] == 1)
                {
                    // 注目画素の状態を格納
                    now_pixel = 1;

                    // 注目画素の8近傍を見る
                    for( J=-1 ; J<=1 ; J++ )
                    {
                        for( I = -1 ; I <= 1 ; I++ )
                        {
                            if(binary_index[j+J][i+I] == 0)
                            {
                                now_pixel = 0;
                                break;
                            }
                        }
                        if(now_pixel == 0) break;
                    }

                    // 注目画素が前景の最頻値の画素のとき
                    if(now_pixel == 1)
                    {
                        // 2値画像の前景の数を更新
                        point_count++;

                        // 前景の数から代表点を均等に選択
                        if( point_count % P2_POINT_COUNT_SKEP == 0 )
                        {
                            // 代表点の座標を格納
                            temp_point_list[l][index_count].x = i;
                            temp_point_list[l][index_count].y = j;

                            // 代表点の数を更新
                            index_count++;
                        }
                    }
                }
            }
        }

        // 代表点の数を格納
        temp_representative_point_count_list[l] = index_count;

        // 配列番号の更新
        l++;

    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：入力画像（パターン2）の2値画像作成
// 引数；入力画像のカラー画像を格納した配列，入力画像の2値画像を格納する配列，テンプレート画像（青チャンネル）の2番目の最頻値を格納する変数，テンプレート画像（赤チャンネル）の2番目の最頻値を格納する変数
// 戻り値：なし
void P2_make_input_binary(unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], bool input_binary[INPUT_SIZE_H][INPUT_SIZE_W], 
    unsigned char *max2_pixel_b, unsigned char *max2_pixel_r)
{
    int i, j , I , J;                                               // カウンタ
    unsigned char input_binary_cp[INPUT_SIZE_H][INPUT_SIZE_W];      // 入力画素の2値画像のコピー
    int now_pixel;                                                  // 注目画素の状態

    //　入力画素の2値画像を作成
    for(j = 0 ; j < INPUT_SIZE_H ; j++ )
    {
        for( i = 0 ; i < INPUT_SIZE_W ; i++ )
        {
            if(input[0][j][i] == *max2_pixel_b && input[2][j][i] == *max2_pixel_r) input_binary_cp[j][i] = 1;                    
            else input_binary_cp[j][i] = 0;
        }
    }


    // ラスタスキャン
    for( j = 0 ; j < INPUT_SIZE_H ; j++ )
    {
        for( i = 0 ; i < INPUT_SIZE_W ; i++ )
        {
            // 配列の初期化
            input_binary[j][i] = 0;
            
            // 注目画素が前景の最頻値のとき
            if(input_binary_cp[j][i] == 1)
            {
                // 状態を格納
                now_pixel = 1;
                input_binary[j][i] = 1;
                
                for( J = -1 ; J <= 1 ; J++ )
                {
                    for( I = -1 ; I <= 1 ; I++ )
                    {
                        if(input_binary_cp[j+J][i+I] == 0)
                        {
                            input_binary[j][i] = 0;
                            now_pixel = 0;
                            break;
                        }
                    }
                    if(now_pixel == 0) break;
                }
            }
        }
    }

}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：パターン2のマッチング
// 引数；入力画像の2値画像を格納した配列，テンプレート画像（2値画像）の代表点の座標を格納した配列，テンプレート画像（2値画像）の代表点の数を格納した配列
// 戻り値：出力座標(Point)
Point P2_matching( bool input_binary[INPUT_SIZE_H][INPUT_SIZE_W],unsigned int temp_representative_point_count_list[P2_THETA_SIZE],Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS])
{
    int i, j, k, I, J;
    Point match;
    unsigned int input_match_count;
    unsigned int input_about_match_count;
    double match_percent, max_percent;

    // 初期化
    match.x = 0, match.y = 0;
    match_percent = 0, max_percent = 0;

    for( j = 0 ; j < J_MAX ; j++ )
    {
        for( i = 0; i < I_MAX ; i++ )
        {
            // 初期化
            input_about_match_count = 0;

            // 中央付近で粗探しマッチングをおこなう
            for( J = MATCH_START; J < MATCH_END_H; J+=MATCH_STEP )
            {
                for( I = MATCH_STEP ; I < MATCH_END_W ; I += MATCH_STEP )
                {
                    input_about_match_count += input_binary[j+J][i+I];
                }
            }

            // マッチング数が閾値以下の場合，次の探索の位置をスキップする
            if(input_about_match_count <= P2_MIN_MATCH_SKIP_THRESHOLD)
            {
                i += P2_SKIP_RATIO;
            }
            // マッチング数がもう一つの識別以下の場合，次の位置でのマッチングにスキップする
            if(input_about_match_count < P2_MIN_MATCH_PROCESS_THRESHOLD) continue;

            // 粗探しマッチングから，この付近に正解座標があると考え，詳細マッチングをおこなう
            for( k = 0 ; k < P2_THETA_SIZE ; k++ )
            {
                // 初期化
                input_match_count = 0;

                // テンプレート画像の代表点でマッチングをおこなう
                for( I = 0 ; I < (int)temp_representative_point_count_list[k] * P2_MATCH_HARF_CHECK_THRESHOLD ; I++ )
                {
                    int y = temp_point_list[k][I].y;
                    int x = temp_point_list[k][I].x;
                    input_match_count += input_binary[j+y][i+x];
                }

                // マッチングの途中である程度のマッチングを得られなかった場合は，マッチングを終了する
                if( input_match_count < temp_representative_point_count_list[k] * P2_MATCH_STOP_THRESHOLD ) continue;

                // 残りのテンプレート画像の代表点でマッチングをおこなう
                for( I = (int)temp_representative_point_count_list[k] * P2_MATCH_HARF_CHECK_THRESHOLD ; I < (int)temp_representative_point_count_list[k] ; I++ )
                {
                    int y = temp_point_list[k][I].y;
                    int x = temp_point_list[k][I].x;
                    input_match_count += input_binary[j+y][i+x];
                }

                // 一致率を計算
                match_percent = (double)input_match_count / (double)temp_representative_point_count_list[k];

                // 一致率が最大の場合，出力座標を更新
                if(max_percent < match_percent)
                {
                    // 一致率最大を行使
                    max_percent = match_percent;

                    //　出力座標を更新
                    match.x = i + W;
                    match.y = j + H;
                }
            }
        }
    }

    return match;
}

/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：回転テンプレート画像（パターン3）の作成
// 引数；回転テンプレート画像のグレースケール画像を格納する配列
// 戻り値：なし
void P3_make_temp_list( unsigned char temp_green_list[P3_THETA_SIZE][TMP_SIZE_H][TMP_SIZE_W] )
{
    int i, j, k;                                              // カウンタ
    double theta;                                             // 回転角度 [rad] 格納用
    double inverse_rotation_matrix[2][2];                     // 逆回転行列 (2×2)

    // バイリニア補間のカウンター
    double x0,y0;   
    double xi,yi;
    int x1,x2,y1,y2;
    double dx,dy;
    double val;

    // テンプレート画像（グレースケール）の回転画像を作成
    for( k=0; k<P3_THETA_SIZE; k++ )
    {
        // 回転なしは計算省略
        if( k==P3_MAX_DEG ) continue;

        // 回転角度を deg → rad に変換
        theta=((double)k-P3_MAX_DEG)*M_PI/180.0;

        // 逆回転行列の作成
        inverse_rotation_matrix[0][0]=cos(theta);
        inverse_rotation_matrix[0][1]=sin(theta);
        inverse_rotation_matrix[1][0]=-sin(theta);
        inverse_rotation_matrix[1][1]=cos(theta);

        // 出力画像でラスタスキャン
        for( j=0; j<TMP_SIZE_H; j++ )
        {
            for( i=0; i<TMP_SIZE_W; i++ )
            {
                // 画像の中心を原点にする
                x0 = i - W;
                y0 = j - H;

                // 逆回転行列でテンプレートの元画像の座標を計算
                xi = inverse_rotation_matrix[0][0]*x0 + inverse_rotation_matrix[0][1]*y0;
                yi = inverse_rotation_matrix[1][0]*x0 + inverse_rotation_matrix[1][1]*y0;

                // 元画像座標を元に戻す
                xi += W;
                yi += H;

                // 範囲外のチェック
                if(xi < 0.0 || xi >= TMP_SIZE_W || yi < 0.0 || yi >= TMP_SIZE_H)
                {
                    temp_green_list[k][j][i]=0;
                    continue;
                }

                //-------------------------------- バイリニア補間で画素値を補間する---------------------------------------
                x1 = (int)xi;
                y1 = (int)yi;
                x2 = x1 + 1;
                y2 = y1 + 1;

                dx = xi - x1;
                dy = yi - y1;
                
                val = (1.0-dx)*(1.0-dy)*temp_green_list[P3_MAX_DEG][y1][x1] + (1.0-dx)*dy*temp_green_list[45][y2][x1] + dx*(1.0-dy)*temp_green_list[45][y1][x2] + dx*dy*temp_green_list[45][y2][x2];
                temp_green_list[k][j][i]=(unsigned char)(val+0.5);
            }
        }
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：回転テンプレート画像（パターン3）の特徴点を生成
// 引数；回転テンプレート画像のグレースケール画像の配列，各回転テンプレート画像の特徴点の数を格納する配列，回転テンプレート画像の特徴点を格納する配列
// 戻り値：なし
void P3_make_temp_feature_point(unsigned char temp_green_list[P3_THETA_SIZE][TMP_SIZE_H][TMP_SIZE_W], int temp_feature_count_list[P3_THETA_SIZE], Point temp_feature_list[P3_THETA_SIZE][P3_MATCH_POINTS] )
{
    // ======変数一覧 =====//
    int i, j, k, I, J;                                                          // カウンタ
    int laplacian_sum;                                                          // ラプラシアンフィルタ処理結果　格納用 
    int grade_row_sum;                                                          // 縦方向のソーベルフィルタ処理結果　格納用
    int grade_col_sum;                                                          // 横方向のソーベルフィルタ処理結果　格納用
    int grade_sum;                                                              // 勾配強度格納用
    int diff;                                                                   // ラプラシアンフィルタ処理結果と勾配強度結果の差分　格納用
    int temp_feature_index_number;                                              // テンプレート画像の特徴点配列番号 格納用　
    const int laplacian_filter[3][3] = { {-1,-1,-1} , {-1,8,-1} , {-1,-1,-1} }; // ラプラシアンフィルタ
    const int sobel_row_filter[3][3] = { {-1,0,1} , {-2,0,2} , {-1,0,1} };      // ソーベルフィルタ（横方向）
    const int sobel_col_filter[3][3] = { {-1,-2,-1} , {0,0,0} , {1,2,1} };      // ソーベルフィルタ（縦方向）


    // =====処理===== //

    // 各回転画像で特徴点を生成する
    for( k=0; k<P3_THETA_SIZE; k++ )
    {
        // 配列番号初期化
        temp_feature_index_number=0;

        // ラスタスキャン
        for( j=1; j<TMP_SIZE_H-1; j++ )
        {
            for( i=1; i<TMP_SIZE_W-1; i++ )
            {
                // 変数初期化
                laplacian_sum = 0;
                grade_row_sum = 0;
                grade_col_sum = 0;

                // 畳み込み演算
                for( J=-1; J<=1; J++ )
                {
                    for( I=-1; I<=1; I++ )
                    {
                        // ソーベルフィルタ
                        grade_row_sum += temp_green_list[k][j+J][i+I] * sobel_row_filter[J+1][I+1];
                        grade_col_sum += temp_green_list[k][j+J][i+I] * sobel_col_filter[J+1][I+1];

                        // ラプラシアンフィルタ
                        laplacian_sum += temp_green_list[k][j+J][i+I] * laplacian_filter[J+1][I+1];
                    }
                }

                // ソーベルフィルタの結果から勾配強度を計算
                grade_sum = floor( sqrt ( grade_col_sum*grade_col_sum + grade_row_sum*grade_row_sum ) );

                // ラプラシアンフィルタと勾配強度の差分を計算
                diff = laplacian_sum - grade_sum;

                // 閾値以上のとき、特徴点として座標保存
                if(diff>P3_DIFF_THRESHOLD)
                {
                    // 座標保存
                    temp_feature_list[k][temp_feature_index_number].x = i;
                    temp_feature_list[k][temp_feature_index_number].y = j;

                    // 配列番号更新
                    temp_feature_index_number++;
                }
            }
        }

        // 各テンプレート画像の特徴点の数を保存
        temp_feature_count_list[k]=temp_feature_index_number;
    }
    
}

/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：入力画像（パターン3）の特徴点を生成
// 引数；入力画像のグレースケール画像の配列，入力画像の特徴点を格納する配列
// 戻り値：なし
void P3_make_input_feature_point( unsigned char input_green[INPUT_SIZE_H][INPUT_SIZE_W], bool input_feature[INPUT_SIZE_H][INPUT_SIZE_W] )
{
    // ======変数一覧 =====//
    int i, j, I, J;                                                         // カウンタ
    int laplacian_sum;                                                      // ラプラシアンフィルタ処理結果　格納用 
    int grade_row_sum;                                                      // 縦方向のソーベルフィルタ処理結果　格納用
    int grade_col_sum;                                                      // 横方向のソーベルフィルタ処理結果　格納用
    int grade_sum;                                                          // 勾配強度格納用
    int diff;                                                               // ラプラシアンフィルタ処理結果と勾配強度結果の差分　格納用

    // フィルター
    const int laplacian_filter[3][3]={{-1,-1,-1},{-1,8,-1},{-1,-1,-1}};     // ラプラシアンフィルタ
    const int sobel_row_filter[3][3]={{-1,0,1},{-2,0,2},{-1,0,1}};          // ソーベルフィルタ（横方向）
    const int sobel_col_filter[3][3]={{-1,-2,-1},{0,0,0},{1,2,1}};          // ソーベルフィルタ（縦方向）


    // =====処理===== //

    // 計算しない箇所の初期化
    for( j=0; j<INPUT_SIZE_H; j++ )
    {
        input_feature[j][0] = 0;
        input_feature[j][INPUT_SIZE_W-1] = 0;
    }

    for( i=0; i<INPUT_SIZE_W; i++ )
    {
        input_feature[0][i] = 0;
        input_feature[INPUT_SIZE_H-1][i] = 0;
    }

    // ラスタスキャン
    for( j=1; j<INPUT_SIZE_H-1; j++ )
    {
        for( i=1; i<INPUT_SIZE_W-1; i++ )
        {
            // 変数初期化
            laplacian_sum = 0;
            grade_row_sum = 0;
            grade_col_sum = 0;

            // 畳み込み演算
            for( J=-1; J<=1; J++ )
            {
                for( I=-1; I<=1; I++ )
                {
                    // ソーベルフィルタ
                    grade_row_sum += input_green[j+J][i+I] * sobel_row_filter[J+1][I+1];
                    grade_col_sum += input_green[j+J][i+I] * sobel_col_filter[J+1][I+1];

                    //ラプラシアンフィルタ
                    laplacian_sum += input_green[j+J][i+I] * laplacian_filter[J+1][I+1];
                }
            }
            
            // ソーベルフィルタの結果から勾配強度を計算
            grade_sum = floor( sqrt( grade_col_sum*grade_col_sum + grade_row_sum*grade_row_sum ) );

            // ラプラシアンフィルタと勾配強度の差分を計算
            diff = laplacian_sum - grade_sum;

            // 閾値以上のとき、特徴点として座標保存
            if(diff>P3_DIFF_THRESHOLD)  input_feature[j][i] = 1;
            else                        input_feature[j][i] = 0;
        }
    }
}


/*---------------------------------------------------------------------------------------------------------------------------------------------*/
// 役割：生成した特徴点を用いてマッチング
// 引数；回転テンプレート画像の特徴点を格納した配列，回転テンプレート画像の特徴点の数を格納した配列，入力画像の特徴点を格納した配列
// 戻り値：出力座標(Point)
Point P3_matching( Point temp_feature_list[P3_THETA_SIZE][P3_MATCH_POINTS], int temp_feature_count_list[P3_THETA_SIZE], bool input_feature[INPUT_SIZE_H][INPUT_SIZE_W] )
{
    int k, j, i, I;                         // カウンタ
    Point match_point;                      // マッチング結果の座標出力 格納用
    unsigned int match_count;               // マッチング個数　格納用
    unsigned int match_threshold=0;         // マッチング個数の閾値 格納用

    // 各回転テンプレートでラスタスキャン
    for( k=0; k<P3_THETA_SIZE; k++ )
    {
        for( j=1; j<J_MAX-1; j++ )
        {
            for( i=1; i<I_MAX-1; i++ )
            {
                // 変数初期化
                match_count=0;

                // 各テンプレートの特徴点の半分とマッチング
                for( I=0; I<temp_feature_count_list[k]/3; I++ )
                {
                    match_count+= input_feature[j+temp_feature_list[k][I].y][i+temp_feature_list[k][I].x];
                }

                // 1つもマッチングしなければ，終了
                if(match_count==0) continue;

                // 残りの特徴点とマッチング
                for( I=temp_feature_count_list[k]/3; I<temp_feature_count_list[k]; I++ )
                {
                    match_count+= input_feature[j+temp_feature_list[k][I].y][i+temp_feature_list[k][I].x];
                }

                // マッチング数が最も高い座標を保存
                if(match_threshold<match_count)
                {
                    // 閾値を更新
                    match_threshold=match_count;

                    // 出力座標を更新
                    match_point.x=i+W;
                    match_point.y=j+H;
                }
            }
        }
    }

    // マッチング結果を出力
    return match_point;
}
// ==========================↑↑↑編集可能↑↑↑==========================