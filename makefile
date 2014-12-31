all:
	gcc parser.c -o parser
	./parser
	gcc arithmetic.c operation.c -o calc -lm 
	./calc
