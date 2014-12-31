#ifndef OPERATION_H_INCLUDED
#define OPERATION_H_INCLUDED
double z_pow(double a, double b);
double z_avg(double a, double b);
int z_mod(int a, int b);
int z_xor(int a, int b);
int z_and(int a, int b);
int z_or(int a, int b);
float z_div(float a, float b);
float z_mul(float a, float b);
float z_add(float a, float b);
float z_sub(float a, float b);
int get_priority(char sym);
float get_func_result(char sym,float a, float b);
#endif