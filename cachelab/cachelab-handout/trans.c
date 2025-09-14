/* 
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */ 

 // S:32; E:1; B:32; C = 1024
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/* 
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded. 
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    // s = 5 ----> S = 32; ---> 32 * 8 = 256 ints = 32*32 bytes 
    // E = 1;
    // b = 5 ---> B = 32 ---> 8 ints;
    // 还要注意：载入的总是以当下地址起始的后32字节...？还是当前所在的已划分好的8字节...？
    // 应该是后者。不然从后向前的遍历次次都是miss了。牵扯到一些“alignment”
    int i, j, tmp;
    // 理论上，分的块足够多，保证每一块内的[j][i]在一次miss之后全都是hit，就可以；
    // 但，还要面对[i][j]可能的eviction的情况。
    // -------------
    // 对角线？什么情况？关注conflict misses，即本来可以hit，但发生了eviction。
    // int m = m/2;
    // int n = n/2;
    // int tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp8;
    if(M == 32){
        for (i = 0; i < 4; i++) { // 第i行（划分为8 * 8 = 64小块）
            for (j = 0; j < 4; j++) { // 第j列
                for(int k = 0; k < 8; k++){ // 小块里的第k行（一小块为4 * 4）
                    int ntmp = -1;
                    for(int q = 0; q < 8; q++){ // 第q列
                        int nrow = i * 8 + k;
                        int ncol = j * 8 + q;
                        if(nrow != ncol){
                            tmp = A[nrow][ncol]; 
                            B[ncol][nrow] = tmp; 
                        }else{
                            ntmp = nrow;
                        }
                        if(ntmp != -1 && q == 7){
                            tmp = A[ntmp][ntmp]; 
                            B[ntmp][ntmp] = tmp;
                        }
                        // 当前8*8架构下，L所占据的set：0，4，8，12，...， // 4会evict掉S，每次都会！
                                                                        // S也会evict掉4.
                                                                        // ***凡是行与列对应的，总是会eviction。***
                                                //每8轮换一次
                        //               S：0，4，8，12，16，20，24，28，每一轮换一次，8轮循环后全都嵌入其中，只是
                                                                    // 首先0发生了eviction，并且会次次都eviction！
                                                                    // 因为读第一行的时候，每个L都在一个set0的范围内。
                                                                    // 读第一列的时候，也总是会在set0之内！
                        //               这后面的S理应全部命中的。8轮循环之内，没有超出已载入的cache的范畴。
                        //               但是L会发生eviction，然后S会再eviction回来。
                        // 总体过程：L0, S0 eviction, L0 eviction，L全中；
                        // L4 evi, S0 evi, s4 eviction, L4 eviction, L全中, S全中；
                        // L8 evi, S4 eviction
                        // *********！！！最直接的，跳过对角线元素不读！对角线在转置的时候本来就不变。！！！*********
                    }
                }
                // int i2 = i+16;
                // int j2 = j+16;
                // tmp = A[i][j];
                // int tmp2 = A[i][j2];
                // int tmp3 = A[i2][j];
                // int tmp4 = A[i2][j2];
                // B[j][i] = tmp; // B[0][0]:14c0a0
                // B[j2][i] = tmp2; // S 14c0a0
                // B[j][i2] = tmp3; // S 14c120 差了80 = 16 * 8 = 144 bytes = 32 ints；
                //                  // 并且，L和S的初始地址对应在set上是一致的。
                //                  // 于是，L所占据的set：0，1，2，3，4，5，（假设初始是0），每8轮循环变化一次，基本上不会
                                // 和S冲突。S是每轮都会变，但很少和L撞见。
                                //       S所占据的：0，4，8，12，16，....，28，每循环变一次。
                                // 后一轮，L：4，5，.....
                                // S：       在此后8轮都不会变，始终0，4，8，...
                                // 后面为什么每一次S都是eviction？7次miss之后，全是eviction
                                // ------------------------
                                // 只要是转秩，总是不可避免地要跨行。
                // B[j2][i2] = tmp4;

            }
        }
    }else if(M == 64){ // 64的情况，每跨1行，64int，对应8个set
                       // 于是L：0；8；16；24；0；8；16；24
                       //    S：0，8，16，24，0，8，16，24；
                       // S在原本是每8轮重复一次，现在变成了每4轮重复一次，都支撑不住读1小行的周期；
                       // 并且，无法载入全部的8列所在cache，只能载入4个，前4列载入的都被后4列覆盖了！
                       // 于是，纵向地看，S全都是eviction。L保持不变，都是7/8的命中率，所以和最初始的版本效率一样！！
                       // 只能考虑4 * 4的情形？
        int a1, a2, a3, a4;
        int b1, b2, b3, b4;
        for (i = 0; i < 64; i += 8) { // 第i行（划分为8 * 8 = 64小块）
            for (j = 0; j < 64; j += 8) { // 第j列
                // STEP1：读前四行，归位左上，错置右上。并且此时cache里就是右上的内容。
                for(int k  = i; k < i + 4; k++){ // 前四行
                    // for(int q = 0; q < 4; q++){ // 前四列
                    //     B[j+q][i+k] = A[i+k][j+q]; // 此处，先开辟了B的四行，j+0~j+3；
                    // }                              // 但此处的四行，只有前四列是正确地使用的。因为如果想store后四列，
                    //                                // 会发生eviction，正常的A该行的后四位就没法hit了。
                    // for(int q = 4; q < 8; q++){ // 后四列，错置块
                    //     B[j+q-4][i+k+4] = A[i+k][j+q]; // 于是A的后四位不能store到正确的位置，而必须要错置到
                    // }                                  // 已经开辟出来的B的四行的后半部分。
                                    // *******注意此处，本来的对应位置是[j+q][i+k]，行少了4，列多了4*******
                a1 = A[k][j + 0];
                a2 = A[k][j + 1];
                a3 = A[k][j + 2];
                a4 = A[k][j + 3];
                b1 = A[k][j + 4];
                b2 = A[k][j + 5];
                b3 = A[k][j + 6];
                b4 = A[k][j + 7];

                B[j + 0][k] = a1;  // 这样罗列可以直接避免eviction。
                B[j + 1][k] = a2;
                B[j + 2][k] = a3;
                B[j + 3][k] = a4;
                B[j + 0][k + 4] = b1;
                B[j + 1][k + 4] = b2;
                B[j + 2][k + 4] = b3;
                B[j + 3][k + 4] = b4;
                }
                // STEP2：

                for(int k = 4; k < 8; k++){ // 前四列
                    // 读取新行时，会发生eviction，所以先要取出保存好的右上部分，归位。
                    // 右上部分本应存储在所开辟的后四行的前四列中
                    a1 = B[j+k-4][i+4];
                    a2 = B[j+k-4][i+5];
                    a3 = B[j+k-4][i+6];
                    a4 = B[j+k-4][i+7]; // set0已经没用了，可以进行读取。
                                        // 目前这里是cache里的，全是hit。
                    b1 = A[i+4][j+k-4];
                    b2 = A[i+5][j+k-4];
                    b3 = A[i+6][j+k-4];
                    b4 = A[i+7][j+k-4]; // 这里是A左下的前四行，还不能存储，因为会造成错置的eviction。
                
                    B[j+k-4][i+4] = b1; // 这里miss和eviction不应该很多吗？？？？？？
                    B[j+k-4][i+5] = b2;
                    B[j+k-4][i+6] = b3;
                    B[j+k-4][i+7] = b4;

                    B[j+k][i+0] = a1; // 还有这里？？？//注意如何将错置复位。
                    B[j+k][i+1] = a2;
                    B[j+k][i+2] = a3;
                    B[j+k][i+3] = a4;
                }
                
                for(int k = 4; k < 8; k++){ // 后四列
                    for(int q = 4; q < 8; q++){
                        B[j+q][i+k] = A[i+k][j+q];
                    }
                }
                
            //     for(int k = 0; k < 8; k++){ // 小块里的第k行（一小块为4 * 4）
            //     int ntmp1 = -1;
            //     int ntmp2 = -1;
            //         for(int q = 0; q < 4; q++){ // 第q列
            //             int n1 = i * 8 + k;
            //             int n2 = j * 4 + q;
            //             if( (k != q) && (k-4 != q)){
            //                 tmp = A[n1][n2];  // 套用32 * 32的方法，作用甚微。
            //                 B[n2][n1] = tmp; // 而，有一个最自然的想法：能不能转换成32 * 32的情形？
            //                                            // 并且问题出现在每行的跨度太大上，能不能先对矩阵做一些预处理，
            //                                            // 调整矩阵的长相？
            //             }else{
            //                 ntmp1 = n1;
            //                 ntmp2 = n2;    
            //             }
            //             if(ntmp1 != -1 && q == 3){
            //                 tmp = A[ntmp1][ntmp2];
            //                 B[ntmp2][ntmp1] = tmp;
            //             }
            //     }
            // }            
            }
        }
    }else if(M == 61){
        int a1, a2, a3, a4;
        for(int i = 0; i < 8; i++){
            for(int j = 0; j < 15; j++){
                for(int k = 0; k < 8; k++){ // k行
                    a1 = A[i*8 + k][j*4 + 0];
                    a2 = A[i*8 + k][j*4 + 1];
                    a3 = A[i*8 + k][j*4 + 2];
                    a4 = A[i*8 + k][j*4 + 3];

                    B[j*4 + 0][i*8 + k] = a1;
                    B[j*4 + 1][i*8 + k] = a2;
                    B[j*4 + 2][i*8 + k] = a3;
                    B[j*4 + 3][i*8 + k] = a4;
                }
            }
        }
        for(int j = 0; j < 15; j++){
            for(int k = 0; k < 3; k++ ){ // k行
                a1 = A[64+k][j*4 + 0];
                a2 = A[64+k][j*4 + 1];
                a3 = A[64+k][j*4 + 2];
                a4 = A[64+k][j*4 + 3];
                
                B[j*4 + 0][64+k] = a1;
                B[j*4 + 1][64+k] = a2;
                B[j*4 + 2][64+k] = a3;
                B[j*4 + 3][64+k] = a4;
            }
        }
        
        for(int i = 0; i < 67; i++){
            B[60][i] = A[i][60];
        }
    }
}

/* 
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started. 
 */ 

/* 
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }    
}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc); 

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc); 

}

/* 
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

