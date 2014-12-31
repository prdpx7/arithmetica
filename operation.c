#include<math.h>
#include "operation.h"
double z_pow(double a, double b){ return pow(a,b); }
double z_avg(double a, double b){ return (a+b)/2; }
int z_mod(int a, int b){ return a%b; }
int z_xor(int a, int b){ return a^b; }
int z_and(int a, int b){ return a&b; }
int z_or(int a, int b){ return a|b; }
float z_div(float a, float b){ return a/b; }
float z_mul(float a, float b){ return a*b; }
float z_add(float a, float b){ return a+b; }
float z_sub(float a, float b){ return a-b; }

int get_priority(char sym){
	switch(sym){
		case '@' : return 7;
		case '$' : return 6;
		case '%' : return 6;
		case '^' : return 5;
		case '&' : return 5;
		case '|' : return 5;
		case '/' : return 4;
		case '*' : return 4;
		case '+' : return 3;
		case '-' : return 3;
		default : return 0;
	}
}
float get_func_result(char sym,float a, float b){
	 switch(sym){
		 case '@' : return z_pow(a, b);
		 case '$' : return z_avg(a, b);
		 case '%' : return z_mod(a, b);
		 case '^' : return z_xor(a, b);
		 case '&' : return z_and(a, b);
		 case '|' : return z_or(a, b);
		 case '/' : return z_div(a, b);
		 case '*' : return z_mul(a, b);
		 case '+' : return z_add(a, b);
		 case '-' : return z_sub(a, b);
		default : return 1;
	}
}
