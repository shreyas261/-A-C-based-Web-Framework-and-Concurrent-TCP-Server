#ifndef FUNCTIONSLIST_H
#define FUNCTIONSLIST_H


void root(char *,void *);
void square(char *,void *);
void cube(char *,void *);
void hello(char *,void *);
void prime(char *,void *);
void pingpong(char *,void *);
void helloworld(char *,void *);
void fibonacci(char *,void *);

void (*function_list[])(char *,void *) = {
    root,
    square,
    cube,
    hello,
    prime,
    pingpong,
    square,
    cube,
    prime,
    fibonacci,
    helloworld
};

#endif