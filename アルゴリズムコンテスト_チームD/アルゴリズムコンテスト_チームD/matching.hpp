#ifndef MATCHING_H_
#define MATCHING_H_

// ============================↓↓↓編集可能↓↓↓========================== //

// -------------------------------------- マクロ定数 --------------------------------------- //

// =====共通定数===== //
#define H TMP_SIZE_H / 2                        // テンプレート画像(y座標)の中央部分 //
#define W TMP_SIZE_W / 2                        // テンプレート画像(x座標)の中央部分 //
#define J_MAX INPUT_SIZE_H - TMP_SIZE_H + 1     // ラスタスキャンの探索範囲(y座標) //
#define I_MAX INPUT_SIZE_W - TMP_SIZE_W + 1     // ラスタスキャンの探索範囲(x座標) //

// =====パターン1の定数===== //
#define P1_THRESHOLD 30                         // SSADの探索範囲(x座標) //
#define P1_STEP 5                               // SSADの探索スキップ幅(x座標) //         

// =====パターン2の定数===== //
#define P2_MAX_DEG 15                           // パターン2の回転の最大値 //
#define P2_MAX_REP_POINTS 1000                  // 回転テンプレート画像の代表点の保存数 //
#define P2_THETA_SIZE 17                        // 回転テンプレート画像の配列数 //
#define P2_THETA_SKIP 2                         // 回転画像作成時の角度スキップ幅 //
#define P2_SEARCH_STEP 50                       // ヒストグラム作成時のダウンサンプリングのスキップ幅 //
#define P2_DEG_ZERO_INDEX P2_THETA_SIZE/2       // パターン2の回転テンプレートの回転なしの配列番号 //
#define P2_POINT_COUNT_SKEP 19                  // テンプレートの代表点の選出個数の幅（回転ありの場合） //
#define P2_DEG_ZERO_POINT_COUNT_SKEP 50         // テンプレートの代表点の選出個数の幅（回転なしの場合） //
#define MATCH_START TMP_SIZE_H/3                // 粗探しマッチングの開始座標(x,y共通) //
#define MATCH_END_H TMP_SIZE_H-MATCH_START      // 粗探しマッチングの終了座標(y座標) //
#define MATCH_END_W TMP_SIZE_W-MATCH_START      // 粗探しマッチングの終了座標(x座標) //
#define MATCH_STEP 10                           // 粗探しマッチングのスキップ幅 //
#define P2_MIN_MATCH_SKIP_THRESHOLD 7           // 粗探しマッチングで次回探索のx座標スキップ実行の閾値 //
#define P2_SKIP_RATIO TMP_SIZE_W*0.4            // 次回探索のx座標スキップ幅 //
#define P2_MIN_MATCH_PROCESS_THRESHOLD 23       // 粗探しマッチングにより，次の粗探しマッチングに移る閾値 //
#define P2_MATCH_HARF_CHECK_THRESHOLD 0.60      // マッチング途中までに使用する代表点の割合 //
#define P2_MATCH_STOP_THRESHOLD 0.25            // マッチング途中での一致率の終了の割合 //

// =====パターン3の定数===== //
#define P3_MAX_DEG 45                           // パターン3の回転の最大値 //
#define P3_THETA_SIZE 91                        // 回転テンプレート画像の配列数 //
#define P3_MATCH_POINTS 500                     // 特徴点の検出最大数 //
#define P3_DIFF_THRESHOLD 300                   // ラプラシアンフィルタと勾配強度の差分の強度の閾値 //

Point matching(unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W]);

// パターン1の関数リスト
Point P1_SSAD(unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W]);

// パターン2の関数リスト
void P2_init(unsigned char *max2_pixel_b, unsigned char *max2_pixel_r, unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W],Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS]);
void P2_make_hist(unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W], unsigned int *hist_b, unsigned int *hist_r, unsigned char *hist_b_number, unsigned char *hist_r_number );
void P2_find_mode(unsigned int *hist_b, unsigned int *hist_r, unsigned char *hist_b_number, unsigned char *hist_r_number, unsigned char *max2_pixel_b, unsigned char *max2_pixel_r);
void P2_make_binary_rotation_template(unsigned char temp[CHANNEL][TMP_SIZE_H][TMP_SIZE_W],unsigned char *max2_pixel_b, unsigned char *max2_pixel_r, unsigned int *temp_representative_point_count_list, Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS]);
void P2_make_input_binary(unsigned char input[CHANNEL][INPUT_SIZE_H][INPUT_SIZE_W], bool input_binary[INPUT_SIZE_H][INPUT_SIZE_W], unsigned char *max2_pixel_b, unsigned char *max2_pixel_r);
Point P2_matching(bool input_binary[INPUT_SIZE_H][INPUT_SIZE_W],unsigned int temp_representative_point_count_list[P2_THETA_SIZE],Point temp_point_list[P2_THETA_SIZE][P2_MAX_REP_POINTS]);

// パターン3の関数リスト
void P3_make_temp_list( unsigned char temp_green_list[91][TMP_SIZE_H][TMP_SIZE_W] );
void P3_make_temp_feature_point(unsigned char temp_green_list[91][TMP_SIZE_H][TMP_SIZE_W],int temp_feature_count_list[91],Point temp_feature_list[91][P3_MATCH_POINTS]);
void P3_make_input_feature_point( unsigned char input_green[INPUT_SIZE_H][INPUT_SIZE_W], bool input_feature[INPUT_SIZE_H][INPUT_SIZE_W]);
Point P3_matching( Point temp_feature_list[91][P3_MATCH_POINTS] ,int temp_feature_count_list[91] , bool input_feature[INPUT_SIZE_H][INPUT_SIZE_W]);
// ============================↑↑↑編集可能↑↑↑========================== //

#endif