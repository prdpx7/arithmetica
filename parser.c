#include<stdio.h>
#include<stdlib.h>
#include<string.h>
char strobj[100][1000];
struct Token{
    char priority;
    char symbol;
    char type[30];
    char function_name[50];
    char definition[300];
};

typedef struct Token Token;

Token tdata[10];
int sor,soc;

void strsplit(char *inp,char sep)
{
    //printf("splitting: %s\n",inp);
    for(int i = 0; inp[i]; ++i)
    {
        if(inp[i]==sep)
        {
            //ignore multiple whitespace
            if(soc > 0)
            {
                strobj[sor][soc] = '\0';
            
                sor += 1;
            }
            soc = 0;
            continue;
        }
        strobj[sor][soc++] = inp[i];
    }
    sor += 1;
    soc = 0;
}
int main()
{
    FILE *fr = fopen("ops.conf","r");
    FILE *fw_fun = fopen("operation.c","w");
    FILE *fw_def = fopen("operation.h","w");
    int ch,idx=0;
    char buff[10000];
    sor = soc = 0;
    while((ch=getc(fr))!=EOF)
    {
        if(ch!='\n')
        {    
            buff[idx++] = ch;
            continue;
        }
        if(idx>0){
            buff[idx]='\0';
        strsplit(buff,' ');
        }
        idx = 0;
    }
    int k = 0;
    printf("symbol\tdata_type\tpriority\tdefinition\n");
    for(int i = 0; i < sor; i+=5)
    {
        
        
        tdata[k].priority = strobj[i][0];
        tdata[k].symbol = strobj[i+1][0];
        strcpy(tdata[k].type, strobj[i+2]);
        strcpy(tdata[k].function_name, strobj[i+3]);
        strcpy(tdata[k].definition, strobj[i+4]);
        printf("%c\t%s\t\t%c\t\t%s\n",tdata[k].symbol,tdata[k].type,tdata[k].priority,tdata[k].definition);
        k++;
    } 
    //fw_def -> operation.h <-> function prototype
    //fw_fun -> operation.c <-> function definition
    fputs("#ifndef OPERATION_H_INCLUDED\n#define OPERATION_H_INCLUDED\n",fw_def);
    fputs("#include<math.h>\n",fw_fun);
    fputs("#include \"operation.h\"\n",fw_fun);
    //building functions for each symbols defined ops.conf file
    for(int i = 0; i < k; ++ i)
    {
        char proto_buf[10000];
        char ret_buf[10000];
        sprintf(proto_buf,"%s %s(%s a, %s b)",tdata[i].type,tdata[i].function_name,tdata[i].type,tdata[i].type);
        sprintf(ret_buf,"{ return %s; }\n",tdata[i].definition);
        fputs(proto_buf,fw_def);
        fputs(";\n",fw_def);
        fputs(proto_buf,fw_fun);
        fputs(ret_buf,fw_fun);
    }

    // building get_priority function
    fputs("\nint get_priority(char sym){\n\tswitch(sym){\n",fw_fun);
    fputs("int get_priority(char sym);\n",fw_def);
    for(int i = 0; i < k; ++i)
    {
        char buffer[10000];
        sprintf(buffer,"\t\tcase '%c' : return %c;\n",tdata[i].symbol,tdata[i].priority);
        fputs(buffer,fw_fun);
    }
    fputs("\t\tdefault : return 0;\n\t}\n}\n",fw_fun);

    //building get_func_result i.e calling function from defined symbol,& get result after operation
    fputs("float get_func_result(char sym,float a, float b){\n\t switch(sym){\n",fw_fun);
    fputs("float get_func_result(char sym,float a, float b);\n#endif",fw_def);
    for(int i = 0; i < k; ++i)
    {
        char buffer[10000];
        sprintf(buffer,"\t\t case '%c' : return %s(a, b);\n",tdata[i].symbol,tdata[i].function_name);
        fputs(buffer, fw_fun);
    }
    fputs("\t\tdefault : return 1;\n\t}\n}\n",fw_fun);
    fclose(fr);
    fclose(fw_def);
    fclose(fw_fun);
    return 0;
}
