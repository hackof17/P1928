#include <stdio.h>
#define N 20001

char stack[N];
int main()
{
    char string[N];
    scanf("%s", string);
    int i=0, flag=0; char c; // i是字符串遍历下标, c是字符缓冲区, flag用于表示栈的层数
    int num=0, t=1, num_stack[3]; // 用于处理栈中的数字
    int string_len = 0; // 栈中字符的总长度
    num_stack[0] = 0; stack[0] = 1; // num_stack[0]用于记录数字的长度, stack[0]用于记录栈中字符串重复的次数
    // 暂定[]中只会有一种字符
    
    while (string[i] != '\0'){
        c = string[i++]; // 自动向后迭代
        if (c == ']') {
            // flag != 0
            flag--;
            if (flag == 0){
                for (int j=0; j<stack[0]; j++){
                    for (int k=0; k<string_len; k++) printf("%c", stack[k+1]);
                }
                string_len = 0; stack[0] = 1;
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
                stack[0] *= num; num = 0; //num及时乘到stack[0]上
            }
        }
        else{ // 这个时候可能是数组也可能是字母, 但都是栈中的数据
            if ('0' <= c && c <= '9') {
                num_stack[num_stack[0]+1] = (int)(c - '0');
                num_stack[0]++;
            }
            if ('A' <= c && c <= 'Z') {
                // 读到字母后首先处理数字栈中的数据
                if (num_stack[0]){
                    for (int i=0; i<num_stack[0]; i++){
                        num += t*num_stack[num_stack[0]-i];
                        t *= 10;
                    }
                    t = 1; num_stack[0] = 0;
                    stack[0] *= num; num = 0;
                }
                // 接下来将[]内的字符读入到stack中, 并记录长度(因为stack[0]记录的是重复次数, 所以单独用一个变量记录长度)
                stack[++string_len] = c;
            }
        }
    }
    return 0;
}