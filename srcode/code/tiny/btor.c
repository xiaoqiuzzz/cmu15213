#include <stdio.h>
// testifying big/small endians
int isLittle(){
    short x = 0x1234;
    char firstb = *(char*)(&x);
    char highb = x >> 8;
    if(firstb == highb){
        return 0;
    }
    return 1;
}
int main(){
    char aa[2] = {'a', 'a'};
    char bb[2] = {'b', 'b'};
    short a = 0x1234; // 0x1234在这两个字节里是怎么排布的？byte1: 0x12；byte2: 0x34？  
                      // 4bits: max15; 8bits: max255；当越过了16进制的一位时，实际上已经使用了下一字节了
                      // 16进制的每一位，占据了4bit；每两位，占据1byte；各进制位之间不会发生侵占，每个byte的
                      // 16进制值和外在看到的完全一样，只是因为权重的高低解释起来不同。
    short b = 0x4321;
    aa[3] = 'a';
    printf("charb: %c\n", bb[1]);
    printf("paa: %p\npbb: %p\n", aa, bb);
    printf("--------------------\n");
    printf("Aaddr: %p\nBaddr: %p\n", &a, &b);
    printf("Abyte2: %x\nBbyte2: %x\n", *((char*)(&a)+1), *((char*)(&b)+1));
    // char，不应该理解为字符，而理解为1字节整型，1字节数据。只是因为有ASCII码这个特殊的byte-character映射，
    // 于是char被赋予了字符型的特殊含义。但本质仍然只是1byte数据。
    
    int size = sizeof(short);  
    if(isLittle()){
        printf("little endeian\n");
    }
    char os = (char)0x1280; // ***在由int到char的强制类型转换中，实际上就是从最低位的方向截取了一字节。
                            // 并且，char是有符号的！0x80及以后，都表示的是负数；
                            // 并且，当用%x输出时，会先把char强制类型转换为int，若原为负数，则会添f。
                            // 于是，以%x输出char时，会是如0xffffff80的形式。
                            // 若想输出0x80，则需要定义os为unsigned char。
    printf("oversized: %x\n", os);
    printf("oversized: %d\n", os);
}
