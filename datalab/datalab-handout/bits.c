/* 
 * CS:APP Data Lab 
 * 
 * <Please put your name and userid here>
 * 
 * bits.c - Source file with your solutions to the Lab.
 *          This is the file you will hand in to your instructor.
 *
 * WARNING: Do not include the <stdio.h> header; it confuses the dlc
 * compiler. You can still use printf for debugging without including
 * <stdio.h>, although you might get a compiler warning. In general,
 * it's not good practice to ignore compiler warnings, but in this
 * case it's OK.  
 */

#if 0
/*
 * Instructions to Students:
 *
 * STEP 1: Read the following instructions carefully.
 */

You will provide your solution to the Data Lab by
editing the collection of functions in this source file.

INTEGER CODING RULES:
 
  Replace the "return" statement in each function with one
  or more lines of C code that implements the function. Your code 
  must conform to the following style:
 
  int Funct(arg1, arg2, ...) {
      /* brief description of how your implementation works */
      int var1 = Expr1;
      ...
      int varM = ExprM;

      varJ = ExprJ;
      ...
      varN = ExprN;
      return ExprR;
  }

  Each "Expr" is an expression using ONLY the following:
  1. Integer constants 0 through 255 (0xFF), inclusive. You are
      not allowed to use big constants such as 0xffffffff.
  2. Function arguments and local variables (no global variables).
  3. Unary integer operations ! ~
  4. Binary integer operations & ^ | + << >>
    
  Some of the problems restrict the set of allowed operators even further.
  Each "Expr" may consist of multiple operators. You are not restricted to
  one operator per line.

  You are expressly forbidden to:
  1. Use any control constructs such as if, do, while, for, switch, etc.
  2. Define or use any macros.
  3. Define any additional functions in this file.
  4. Call any functions.
  5. Use any other operations, such as &&, ||, -, or ?:
  6. Use any form of casting.
  7. Use any data type other than int.  This implies that you
     cannot use arrays, structs, or unions.

 
  You may assume that your machine:
  1. Uses 2s complement, 32-bit representations of integers.
  2. Performs right shifts arithmetically.
  3. Has unpredictable behavior when shifting if the shift amount
     is less than 0 or greater than 31.


EXAMPLES OF ACCEPTABLE CODING STYLE:
  /*
   * pow2plus1 - returns 2^x + 1, where 0 <= x <= 31
   */
  int pow2plus1(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     return (1 << x) + 1;
  }

  /*
   * pow2plus4 - returns 2^x + 4, where 0 <= x <= 31
   */
  int pow2plus4(int x) {
     /* exploit ability of shifts to compute powers of 2 */
     int result = (1 << x);
     result += 4;
     return result;
  }

FLOATING POINT CODING RULES

For the problems that require you to implement floating-point operations,
the coding rules are less strict.  You are allowed to use looping and
conditional control.  You are allowed to use both ints and unsigneds.
You can use arbitrary integer and unsigned constants. You can use any arithmetic,
logical, or comparison operations on int or unsigned data.

You are expressly forbidden to:
  1. Define or use any macros.
  2. Define any additional functions in this file.
  3. Call any functions.
  4. Use any form of casting.
  5. Use any data type other than int or unsigned.  This means that you
     cannot use arrays, structs, or unions.
  6. Use any floating point data types, operations, or constants.


NOTES:
  1. Use the dlc (data lab checker) compiler (described in the handout) to 
     check the legality of your solutions.
  2. Each function has a maximum number of operations (integer, logical,
     or comparison) that you are allowed to use for your implementation
     of the function.  The max operator count is checked by dlc.
     Note that assignment ('=') is not counted; you may use as many of
     these as you want without penalty.
  3. Use the btest test harness to check your functions for correctness.
  4. Use the BDD checker to formally verify your functions
  5. The maximum number of ops for each function is given in the
     header comment for each function. If there are any inconsistencies 
     between the maximum ops in the writeup and in this file, consider
     this file the authoritative source.

/*
 * STEP 2: Modify the following functions according the coding rules.
 * 
 *   IMPORTANT. TO AVOID GRADING SURPRISES:
 *   1. Use the dlc compiler to check that your solutions conform
 *      to the coding rules.
 *   2. Use the BDD checker to formally verify that your solutions produce 
 *      the correct answers.
 */


#endif
//1
/* 
 * bitXor - x^y using only ~ and & 
 *   Example: bitXor(4, 5) = 1
 *   Legal ops: ~ &
 *   Max ops: 14
 *   Rating: 1
 */
int bitXor(int x, int y) {
  return (~(x & y))&(~(~x & ~y)); // ~(x&y)，but extra 1s whose original bits that are all 0s, to pick out those 1s,
                                  // use mask.
                                  // it's easier to think in sets. but notice how to achieve union
                                  // using just supplementary and intersection.
}
/* 
 * tmin - return minimum two's complement integer 
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
  
  return 1<<31;

}
//2
/*
 * isTmax - returns 1 if x is the maximum, two's complement number,
 *     and 0 otherwise  
 *   Legal ops: ! ~ & ^ | +
 *   Max ops: 10
 *   Rating: 1
 */
int isTmax(int x) {
  // max: 0111111; (max << 1) + 1  = -1
  // max+1 = min = 10000000
  // ~max = 10000000 = min **** ~max & 11111111;
  // ~x+1 = -x;
  // ~min+1 = max + 1 = min, 即min的相反数和0一样，是其本身
  // (~(max+1)+1) == max+1 = min = 10000000 
  // otherwise0......~x+1 = x+2 = -x // x = -1就可以做到
  return (!((~(x+1)+1)^(x+1))) & (!!(~x));
  // how to tell 00000000 & 1000000?
}
/* 
 * allOddBits - return 1 if all odd-numbered bits in word set to 1
 *   where bits are numbered from 0 (least significant) to 31 (most significant)
 *   Examples allOddBits(0xFFFFFFFD) = 0, allOddBits(0xAAAAAAAA) = 1
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 2
 */
int allOddBits(int x) {
  // 8 bits allowed
  int comp  = 0xaa; // 10101010
  int p0 = x & comp;
  int p1 = (x>>8) & comp;
  int p2 = (x>>16) & comp;
  int p3 = (x>>24) & comp;
  return !((p0 & p1 & p2 & p3)^comp);
}
/* 
 * negate - return -x 
 *   Example: negate(1) = -1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 5
 *   Rating: 2
 */
int negate(int x) {
  // 1000; 0101= 5; 1010= -6;  just ~x+1
  return ~x+1;
}
//3
/* 
 * isAsciiDigit - return 1 if 0x30 <= x <= 0x39 (ASCII codes for characters '0' to '9')
 *   Example: isAsciiDigit(0x35) = 1.
 *            isAsciiDigit(0x3a) = 0.
 *            isAsciiDigit(0x05) = 0.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 15
 *   Rating: 3
 */
int isAsciiDigit(int x) {
  int cmp1 = 0x30;
  int cmp2 = 0x39;
  int z1 = x + (~cmp1+1);
  int z2 = ~x+1 + cmp2;
  return ((z1>>31)|(z2>>31))+1;
}
/* 
 * conditional - same as x ? y : z 
 *   Example: conditional(2,4,5) = 4
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 16
 *   Rating: 3
 */
int conditional(int x, int y, int z) {
  //  x->y (x != 0)
  // !x->z (x == 0;)
  // y ^ z, 不同之处  
  // (!!x) 0->0, 1->1; 
  // 0 operate on is x; 1 operate on is y
  // x = 0, then y; (x^y) = y; 
  // 必须记录下y、z的差异，并且由x的值可以决定这些差异...
  // 
  // ((~(!x)+1) & y) | ((~(!!x)+1) & z)

  return ((~(!x)+1) & z) | ((~(!!x)+1) & y);
}
/* 
 * isLessOrEqual - if x <= y  then return 1, else return 0 
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 */
int isLessOrEqual(int x, int y) {
  // y-x >= 0 ->>>> 1
  // y-x < 0 ->>>> 0
  // 
  // 
  // 
  int cmp = y+(~x+1);
  return !(cmp>>31);
}
//4
/* 
 * logicalNeg - implement the ! operator, using all of 
 *              the legal operators except !
 *   Examples: logicalNeg(3) = 0, logicalNeg(0) = 1
 *   Legal ops: ~ & ^ | + << >>
 *   Max ops: 12
 *   Rating: 4 
 */
 // 说明前面不用!也做得出来......
int logicalNeg(int x) {
  // 0011
  // some bits 1; 
  // ((~x+1) +x) hot to zero?
  // (~x+1) & ~x
  // x + ~x
  // ~x<<31
  // one thing to notice: ~0+1 = 0.
  // ((~x+1)^x) >> 31 ->1(if x!= 0)
  //  注意int_min. 输出也是0
  // 1000 0111 
  // 0000 1111
  return ((((~x+1)^x) >> 31)+1) & ((x>>31) + 1); 
}
/* howManyBits - return the ***minimum*** number of bits required to represent x in
 *             two's complement
 *  Examples: howManyBits(12) = 5
 *            howManyBits(298) = 10
 *            howManyBits(-5) = 4
 *            howManyBits(0)  = 1
 *            howManyBits(-1) = 1
 *            howManyBits(0x80000000) = 32
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 90
 *  Rating: 4
 */
int howManyBits(int x) {
  // to find the most significant bit and!! to simplify it
  // 12 >> 10
  // x = 12  -->  00000000000 01011; if(xxx) right shift;
  
  // 0000000000 1111，如何呢？
  // 如何计算其中1的个数？
  // 如何找到最高位的1？？？
  // x+~x = 1111 =15
  // !!x + !!(x>>1) + !!(x>>2)
  //------------------------
  // 四位四位地取就行了。

  // int p1 = x & 0xff; 
  // int p2 = (x>>8) & 0xff;
  // int p3 = (x>>16) & 0xff;
  // int p4 = (x>>24) & 0xff;

  // if(p4)
  //   int b16,b8,b4,b2,b1,b0;
  //   int flag=x>>31;
  //   x=(flag&~x)|(~flag&x); //x为非正数则不变 ,x 为负数 则相当于按位取反
  //   b16=!!(x>>16) <<4; //如果高16位不为0,则我们让b16=16
  //   x>>=b16; //如果高16位不为0 则我们右移动16位 来看高16位的情况
  //   //下面过程基本类似
  //   b8=!!(x>>8)<<3;
  //   x >>= b8;
  //   b4 = !!(x >> 4) << 2;
  //   x >>= b4;
  //   b2 = !!(x >> 2) << 1;
  //   x >>= b2;
  //   b1 = !!(x >> 1);
  //   x >>= b1;
  //   b0 = x;
  // return b0+b1+b2+b4+b8+b16+1;
  
  // 先只考虑正数：0...11111111
  // 最基础思路，右移一位之后检查是否为0，如否则+1，形如!!(x>>1)，
  // 但这样太麻烦了，需要操作31次。
  // 如果一次操作4位呢？!!(x>>4)<<2，似乎可以减少到8次，但是不知道
  // 该从哪里停止，检测最后小于4位的部分。那似乎，应该要有操作2位、1位
  // 的情况。并且，在一次4位之后立马就该2位、1位了，不然的话，因为不知道
  // 从哪里停止，是不可能得到准确的结果的。但首次判断4位，确实减少了工作量。
  // ......
  // 16位呢？一次判断16位，移位之后，若非0，则只剩下16位需要判断；若0，那也只需要
  // 判断16位；然后8，4，2，1......还需判断的位数，就是32-移位数
  int sgn = x>>31; // 根据符号决定x的操作
                   // !!sgn，则取反；!sgn，则不做操作
                   // 负数，sgn = 0000000000; 正数，sgn = 11111111111
                   // 注意这里是算数右移！！！
  x = (sgn & (~x))|((~sgn) & x) ;
  int b16, b8, b4, b2, b1, b0;
  b16 = (!!(x>>16))<<4;
  x = x >> b16;
  b8 = (!!(x>>8))<<3;
  x = x >> b8;
  b4 = (!!(x>>4))<<2;
  x = x >> b4;
  b2 = (!!(x>>2))<<1;
  x = x >> b2;
  b1 = (!!(x>>1))<<0;
  x = x >> b1;
  b0 = (!!x); // b0是只剩1位需要判断的情况
          
  int res = b16+b8+b4+b2+b1+b0+1; // +1是为符号位。如果0，恰好1；其他正数至少要2.
                                  // 不必担心超限 
                                  // 因为全部划归正数，至多31位有效位
  // 考虑负数的情况，1001111111...1011
  // “至少”，则首先要把多余的1去掉。最左端连续的1，可以一直缩减至剩1个。
  // 其余的像正数一样判定就好了。
  // 一个方法就是取反，这样高位的连续1会变成0，碰到首个0才是首1。这些位数
  // 再+1就是总位数。即使是-1的情况也能cover住。

  return res;
  
}
//float
/* 
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatScale2(unsigned uf) {
  // float: (-1)^s * M * 2^E
  // bit form: s31, exp30-23, frac22-0
  // E = exp-bias, M = 1.frac
  // --------------------------
  // 2*f，就是E+2，也就是exp+2
  unsigned exp = ((uf<<1)>>24);
  unsigned sign = uf>>31;
  unsigned frac = (uf<<9)>>9;
  unsigned exp2 = exp;
  // 准备运算 8 = 1000
  unsigned hfrac = frac>>22;

  // if(hfrac){
  //   exp2 = exp+1;
  // }else{
  //   frac = frac<<1; //这里注意，frac若0，意味着uf是0或者inf，此时exp2不做任何操作，结果也是符合的。
  // } //wrong!!!只有exp==0xff时，frac才能直接*2，因为是1.frac，而非0.frac！

  if(!hfrac && !exp2){
    frac = frac << 1;
  }else if(!exp2){ //************KP!!
                   // 注意float从denormlized到normalized的变化！
                   // uf<1，而uf*2>1
                   // exp肯定是要+1了，frac的变化是什么呢？1.cfrac*2 = frac*2
                   // frac = 110000 = 3/4; *2 = 3/2; 经过这里的操作，确实变成了1.5。
                   // 左移一位，然后.前加一。这是因为：
                   // 最高位权重1/2，整体左移一位之后正好是*2，最高位权重变成1，
                   // 但实际位数限制必须丢掉最高位，于是再加1正好与原来相等。
                   // 从denormalized到normalized的变化是平滑的......？？？
                   // 
    frac = frac << 1;
    exp2 = exp+1; // 这是因为，exp计算方式的变化。在denormlized的情况下，exp = 1-bias
                  // 此处的*2也是相当于作用在frac上的，而要维持exp不变，故+1。
  }else{
    exp2 = exp+1;
  }

  // 不能直接拿exp2 0xff做减法，那unsigned怎么比较大小呢？
  // 溢出的情况怎么处理呢？是直接infinity了，还是不是？
  // 直接exp+2是不是错了？比如说，0.4*2^e，frac还是有空间的。
  // 如果frac最高位非0，那就该先frac*2，否则，再exp2

  if(exp2 >= 0xff){
    exp2 = 0xff;
    if(frac>0){
      return uf;    
    }
  }

  unsigned p1 = sign<<31; // exp bits ready with other bits zero;
  unsigned p2 = exp2<<23;
  unsigned p3 = frac; 
  
  return p1|p2|p3;
}
/* 
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int floatFloat2Int(unsigned uf) {
  // ??directly return uf??
  unsigned exp = ((uf<<1)>>24);
  unsigned sign = (uf>>31);
  unsigned frac = (uf<<9)>>9;

  // how to translate?
  // exp is the key. maxE = 126 = 11111110 - 127 
  // that is max right shift 127
  // when exp = 127, E = 0. when exp<127, definitely 0.
  if(exp < 127){
    return 0;
  }
  // when exp >= 127, abs(uf)>=1
  // consider right shift. At most 31 shift of frac.
  // 1.xxxx * 2^E. xxxx part is exactly the frac.
  if(exp >157){
    return 0x80000000u;
  }
  // then translate
  int n = exp - 127;
  // 还需要知道frac的有效数字位数，并且在最前面补一个1，再进行左移
  // 可以用while了......
  // 如果n>frac位数，该左移；如果n==frac位数，不动；如果n<frac位数，该右移
  unsigned tfr = frac;
  int p = 0;
  while(tfr){
    tfr = tfr>>1;
    p = p+1;
  }
  while(p>n){
    frac = frac>>1;
    p = p - 1; 
  }
  while(p<n){
    frac = frac<<1;
    p = p+1;
  }
  unsigned p1 = 1<<p;
  int res = frac^p1;
  if(sign){
    return ~res+1;
  }else{
    return res;
  }
}
/* 
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 * 
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while 
 *   Max ops: 30 
 *   Rating: 4
 */
unsigned floatPower2(int x) {
  // power in the form of right shift & left shift
  // if x > 0, left shift 0000010 by x bit. && ..........
  // if x < 0, right shift 1000000(23 bits in total). && x > -23
  // if x = 0, return 1;
  // above is wrong----------------------------------------
  // x is the exponent. effective when -126<x<127
  // when x is smaller than -(126+23) = -149, or greater than 127, legal.
  // when x is smaller than -126, denormalized.
  if(x<-149){
    return 0;
  }
  if(x>127){
    return 0x7f800000;
  }
  if(x<-126){
    int y = -x - 126;
    return 0x80000000>>(8+y);  
  }
    int exp = x + 127;
    return exp << 23;
}
