to build & execute simply run
$ make

-----
info:

ops.conf
--------
config file for custom mathematical operation
eg:
    priority(op_precedence)  symbol  data_type   function_name   definition
    7                        @       double      z_pow           pow(a,b)

parser.c
--------
will parse ops.conf file & generate respective function_prototype(operation.h) & function_definition(operation.c) which will included in
our expression evaulator code
(a program to write another programs)


arithmetic.c
------------
parsing expression & evaluate it based on our ops.conf 
flag: -lm for math.h to work in gcc



