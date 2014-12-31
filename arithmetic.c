#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include "operation.h"
char sym_stack[1000];
int top = -1;
int is_empty()
{
    if(top == -1)
        return 1;
    return 0;
}
void push(char ch)
{
    sym_stack[++top] = ch;
}
char pop()
{
    if(top >= 0)
        return sym_stack[top--];
    return '\0';
}
int main()
{
    int tc;
    printf("enter testcase:");
    scanf("%d",&tc);
    //take newline after tc  otherwise fgets will fetch it & screw one testcase
    getchar();
    while(tc--){
        top = -1;
    float result = 0;
    char expr[10000];
    float num[100];
    int k = 0,j;
    printf("enter expression:\n");
    fgets(expr,10000,stdin);
    for(int i = 0; expr[i]; ++i)
    {
        /*
        printf("num content\n");
        for(int q = 0; q < k; ++q)
            printf("%f, ",num[q]);
        printf("\nsym_stack content:\n");
        for(int q = 0; q < top; ++q)
            printf("%c..",sym_stack[q]);

        printf("------\n");
        */
        if(isdigit(expr[i]))
        {
            num[k] = 0;
            int ctr = 1;
            for(j = i; expr[j] && isdigit(expr[j]); ++j)
            {
                num[k] = num[k]*10 + (expr[j] - '0');
                ++ctr;
            }

           // printf("num[%d]:%f\n",k,num[k]);
            k += 1;
            i = j-1;
            continue;
        }
        if(expr[i] == '(')
        {
            push(expr[i]);
        }

        else if(expr[i] == ')')
        {

            while(!is_empty() && sym_stack[top]!='(')
            {
                
                num[k-2] = get_func_result(pop(),num[k-2],num[k-1]);
                k = k-1;
            }
            pop();
        }
        else
        {
            // because of "<=" in priority ; expr "2@2@2@2" will evaluated as "((2@2)@2)@2)" instead of "(2@(2@(2@2)))" where x@a => pow(x,b)
            while(!is_empty() && get_priority(expr[i]) <= get_priority(sym_stack[top]))
            {
                //printf("expr[%d]:%c\n",i,expr[i]);
                //printf("sym_stack_top:%c\n",sym_stack[top]);
                num[k-2] = get_func_result(pop(),num[k-2],num[k-1]);
                k = k-1;
            }
            push(expr[i]);
        }
    }
    while(!is_empty() && k-2 > 0)
    {

        num[k-2] = get_func_result(pop(),num[k-2],num[k-1]);
        k = k - 1;
    }
    
        printf("%f\n",num[0]);
    }
    return 0;
}
