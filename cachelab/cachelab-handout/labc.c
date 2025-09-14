#include<stdio.h>
#include <stdlib.h>
int main()
{
    FILE* fp;
    fp = fopen("labfscanf.txt", "w+");
    fputs("I 123456789,ad?\n", fp);

    char str1[100];
    printf("addr of s1: %p\n", str1);
    char str2[100];
        printf("addr of s2: %p\n", str2);

    unsigned long int num2;
    char str3[100];
        printf("addr of s3: %p\n", str3);

    rewind(fp);
    int x = fscanf(fp, " %s %lx,%s", str1, &num2, str3);  // fscanf是没办法把连在一起的字符串分开读的。
                                                    // 它也不能读空格，只会把空格当作分隔符
                                                    // 如果在format里强行分隔开，那么只会读第一个连续的字符串。
                                                    //--------------------------------------------
                                                    // format里面的空格还是起作用的！？？？？
                                                    // 开头空格，确实可以把input开头的空格省掉
                                                    // 并且，如果input里面没有空格，则没有影响。
                                                    // 确实如其言，format空格的作用，是有空格则跳过，没有则不起任何作用。
                                                    // 并且证明了是%s是到空格为止，下一次读取时，是从空格开始。
                                                    // 如果format里不加空格，第二个%c就会读取为空格。
                                                    // 但是%s是不会读空格的，即使开头在空格。会直接省略掉。
                                                    // ,是完全没效果的......
                                                    //[^,]会从当前开始，一直读到,为止，空格也会读进去。
                                                    // 现在的格式就完美了！
                                                    // ----------------------------
                                                    // 如果是%s，就会全都读进去；但如果是%x，那就可以用上,分隔了。
                                                    // ----------------------------
                                                    // 为什么str1留的空间不够会造成乱码？？？
                                                    // 为什么留空间够了就不乱码？？自动有个'\0'了？？？
                                                    // >3，不会乱码，不会算入b的内容。
                                                    // ---------------------------
                                                    // 这里%c限定的，感觉更多意义上只是读取字符的个数，
                                                    // 而对写入的对象的格式，没有强制要求，不一定非得是char，char*
                                                    // 也行......？？？
                                                    // 这牵扯的就是C语言里char和string的关系......
    //char* s[] = { "shit", "bug"};
    char b[] = "ss";  // 为什么这里和str1还有联系？？？？？？？
    char q[] = "llll";
    printf("addr of b: %p\n", b);
    int a = 123;
    printf("----------------------\n");
    //char* t = strncpy_s(q, b, 2);
    printf("%s\n", str1); // 为什么%c对应的要是int？？？？ASCII？？？char的值只有-128~127？？
    // printf("%s\n", str2);
    printf("%x\n", num2);
    printf("%s\n", str3);
    // printf("%d\n", x);
    printf("----------THE END--------------\n");
    long int li;
    printf("%d\n", sizeof(long long int));
    return 0;
}
// int main()
// {
//     char str1[10], str2[10];
//     int yr;
//     FILE* fileName;
//     fileName = fopen("anything.txt", "w+");
//     fputs("Welcome to", fileName);
//     rewind(fileName);
//     fscanf(fileName, "%s %s %d", str1, str2, &yr);
//     printf("----------------------------------------------- \n");
//     printf("1st word %s \t", str1);
//     printf("2nd word  %s \t", str2);
//     printf("Year-Name  %d \t", yr);
//     fclose(fileName);
//     return (0);
// }