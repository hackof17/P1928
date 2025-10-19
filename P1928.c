#include <stdio.h>
#define N 20001

char stack[11][N];
int S_top[11];
int main()
{
    char string[N];
    scanf("%s", string);
    int i=0, flag=0; char c; // i是字符串遍历下标, c是字符缓冲区, flag用于表示栈的层数
    int num=0, t=1, num_stack[3]; // 用于处理栈中的数字
    int string_len = 0; // 栈中字符的总长度
    num_stack[0] = 0; // num_stack[0]用于记录数字的长度
    // S_top 用于记录各层栈的头指针位置, stack[i][0] 用于记录各层栈中数据的重复次数(用于回写到上一层栈)
    for (int i=0; i<11; i++) {
        S_top[i] = 1;
        stack[i][0] = 1;
    }
    // 暂定[]中只会有一种字符
    
    while (string[i] != '\0'){
        c = string[i++]; // 自动向后迭代
        if (c == ']') { //栈结束之后写回到上一层栈里, 本层栈回复初始化(top指针 & stack[flag][0])
            // flag != 0
            flag--;
            if (flag == 0){ // 如果flag==0说明已经不在栈中, 所以直接将顶层栈的数据输出
                for (int j=0; j<stack[flag+1][0]; j++){
                    for (int k=1; k<S_top[flag+1]; k++) printf("%c", stack[flag+1][k]);
                }
                S_top[flag+1] = 1; stack[flag+1][0] = 1;
            } else { // 写回到上层栈
                for (int j=0; j<stack[flag+1][0]; j++){
                    for (int k=1; k<S_top[flag+1]; k++) stack[flag][S_top[flag]++] = stack[flag+1][k];
                }
                S_top[flag+1] = 1; stack[flag+1][0] = 1;
            }
        }
        else if (c != '[' && !flag) printf("%c", c);
        else if (c == '[') {
            flag++;
            // 数字的后面可能是字母或者'[', 所以两个地方都需要先把重复次数做出来, 这样子更深层栈的数字才有空间
            if (num_stack[0]){
                for (int i=0; i<num_stack[0]; i++){
                    num += t*num_stack[num_stack[0]-i];
                    t *= 10;
                }
                t = 1; num_stack[0] = 0;
                stack[flag-1][0] *= num; num = 0; //出现[说明进入了新的栈, 此时num所表示的是上一层栈的迭代次数
            }
        }
        else{ // 这个时候可能是数组也可能是字母, 但都是栈中的数据
            if ('0' <= c && c <= '9') {
                num_stack[num_stack[0]+1] = (int)(c - '0');
                num_stack[0]++;
            }
            if ('A' <= c && c <= 'Z') {
                // 读到字母后首先处理数字栈中的数据, 栈内出现的数字是本层栈的迭代次数
                if (num_stack[0]){
                    for (int i=0; i<num_stack[0]; i++){
                        num += t*num_stack[num_stack[0]-i];
                        t *= 10;
                    }
                    t = 1; num_stack[0] = 0;
                    stack[flag][0] *= num; num = 0;
                }
                // 接下来将[]内的字符读入到stack中, 并记录长度(S_top专门用来记录各个栈的头指针位置)
                stack[flag][S_top[flag]++] = c;
            }
        }
    }
    return 0;
}