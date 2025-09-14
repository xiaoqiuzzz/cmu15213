#include "cachelab.h"
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <stdio.h>
// #include <stdio.h>
struct line{
  bool valid;
  unsigned long tag;
  int stamp;
};

int power2(int x){
    int power = 1;
    for(int i = 0; i < x; i++){
        power = power*2;
    }
    return power;
}

void cacheInilization(){
    // Incompatible pointer types passing 'struct line[S][E]' to parameter of type 'struct line **'
    // 怎么？如果同时声明数组的大小，数组大小也成了数据类型的一部分了？
}

void updateStamp(int i, struct line** cache, int nSet, int E){
    for(int k = 0; k < E; k++){
        cache[nSet][k].stamp++;
    }
    cache[nSet][i].stamp = 0;
}

int findLRU(struct line** cache, int nSet, int E){
    int max = 0;
    int LRU = 0;
    for(int i = 0; i < E; i++){
        if(cache[nSet][i].stamp > max){
            max = cache[nSet][i].stamp;
            LRU = i;
        }
    }
    return LRU;
}

void catch(int nSet, int S, unsigned long Tag, struct line **cache, int E, int* hit, int* miss, int* eviction){
    int notValid = -1;
    nSet = nSet % S;
    for(int i = 0; i < E; i++){
        // 懂了。nSet可能会越界，要mod。
        if(Tag == cache[nSet][i].tag && cache[nSet][i].valid){
            updateStamp(i, cache, nSet, E);
            (*hit)++;
            return;
            // return 1; // hit
        }else{
            // (*miss)++;
            if((!cache[nSet][i].valid) && (notValid == -1)){
                notValid = i;
            }
        }
    }
    (*miss)++;
    if(notValid != -1){
        cache[nSet][notValid].valid = true;
        cache[nSet][notValid].tag = Tag;
        updateStamp(notValid, cache, nSet, E);
    }else{
        int nEvict = findLRU(cache, nSet, E);
        cache[nSet][nEvict].tag = Tag;
        updateStamp(nEvict, cache, nSet, E);
        (*eviction)++;
    }
}
void printSummary(int hits,  /* number of  hits */
				  int misses, /* number of misses */
				  int evictions){

        printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
        }


int main(int argc, char* argv[])
{
    // input: a series of memory location, and the corresponding needed size
    // the size matters, but the problem has assumed memory addr allignment, so can be ignored.
    // just care about the addr.
    // allignment的意思，大概就是，如果以8字节为单位对齐，从第一个指令开始（假设起始为位置0），
    // 每一个指令的起始位置s、终止位置d，一定在 “同一个” 8字节块内。亦即，0 <= s mod 8, d mod 8 <= 7
    // 只要vaild、tag对了，就是hit。
    // ******不全是。题目只要求对非I的操作进行处理，I在内存中当然是按顺序执行下来的，所以如果说是只考虑I的cache，
    // 那只要按顺序载入就好了。在I之后，跟随的实际的对数据的操作指令，比如取内存某个位置（离I的地方很远）的数据，
    // 才是应该重点考虑的。这些数据操作指令并非顺序的。
    // ？？？？？但为什么实际的地址中会有10位的？？？？？

// STEP1: READ THE INPUT
    int s = 4; int E = 2; int b = 2;
    FILE* trace;
    int op = 0;
    while ((op = getopt(argc, argv, "hvs:E:b:t:")) != -1){
        switch (op){
            case 'h':
                printf("emmmmmm");
                break;
            case 'v':
                printf("emmmmmm");
                break;
            case 's':
                s = atoi(optarg);
                break;
            case 'E':
                E = atoi(optarg);
                break;
            case 'b':
                b = atoi(optarg);
                break;
            case 't':
                // read file
                trace = fopen(optarg, "r");
                break;
            }
       }
    // cache模型参数
    int nTag = 64 - s - b;  
    int S = power2(s); 
    // int B = power2(b);
    struct line** cache; // what happens when declaration of an array???
                             // 如果这么定义，就不好作为参数传递了？？？
    // cacheInitilization();
    cache = (struct line **)malloc(sizeof(struct line *) * S);
    for (int i = 0; i < S; i++) {
        cache[i] = (struct line *)malloc(sizeof(struct line) * E);  // 每一组有E行
        for (int j = 0; j < E; j++){
            cache[i][j].valid = false;
            cache[i][j].tag = 0;
            cache[i][j].stamp = 0;
        }
    }
    // for(int i = 0; i < S; i++){
    //     for(int j = 0; j < E; j++){
    //         // malloc???
    //         cache[i][j].valid = false;
    //         cache[i][j].tag = 0;
    //         cache[i][j].stamp = 0;
    //     }
    // }

    // 数据地址参数
    char type; unsigned long addr; int size;
    int miss = 0; int hit = 0; int eviction = 0;
    while(fscanf(trace, " %c %lx,%d", &type, &addr, &size) != -1){
        // 这样一条条读，那就不用再额外定义数组了。针对每一条处理即可。
        if(type != 'I'){
            // 处理addr;
            int nSet = (((addr << nTag) >> nTag) >> b);
            // int nSet = (addr >> b) & ~(~0u << s); // ？？？？嗯？？？是我nSet求错了？？？？
            unsigned long Tag = (addr >> (s+b));
            catch(nSet, S, Tag, cache, E, &hit, &miss, &eviction);
            if(type == 'M'){
                catch(nSet, S, Tag, cache, E, &hit, &miss, &eviction);
            }
            // int tmp = catch(nSet, Tag, cache, E);
            // if(tmp == 1){
            //     hit++;
            // }else{
            //     miss++;
            //     if(tmp == 3){
            //         eviction++;
            //     }
            // }
        }
    }

    // given s, e, b
    // thus determine the cache model
    // 2^s: num of sets(s: num of set bits); e: lines per set; 2^b: block size(num of block bits);
// STEP2: CONSTRUCT THE CACHE MODEL
    // int s = 4;  int e = 4;   int b = 6; // 参数b其实用不着，只用来决定tag的位数
    // // line，只在差了set*line*block倍的时候才会发挥作用，因为set是通过mod运算确定的。
    // // 于是同一个set的不同line，tag一定不同。
    // int tag = 64 - s - b; // 取决于32/64位了；num of bits。
    //                       // 简化的模型，只要tag和set确定了，就hit。    
    // int S = power2(s);
    // int E = e;
    // struct line cache[S][E];
    // initialization of cache


    // for each location, trace in cache model with corresponding rules 
    // parse the address.
// STEP3: RUN THE MODEL
    // 对每一个addr，要取前tag位，中间的s位
    // 由s定位set位置，遍历set里面的lines，如果有tag符合且valid == 1，则为hit
    // 否则，则为miss：如果lines有空，则插入到空位里；
    // 如果没空，那就按照locality的原则，选择最不常用的覆盖掉，发生一次evict
    
    printSummary(hit, miss, eviction);
    return 0;
}
