#include <stdio.h>
#include <string.h>
#include <stdlib.h>


void root(char * out,void * in){
    strcpy(out,"Hello World");
    return;
}

void square(char * out,void * in){
    if(strcmp(in," ") == 0){
        sprintf(out,"%d",1);
        return;       
    }
    int num = atoi((char *)in);
    num = num*num;
    sprintf(out,"%d",num);
    return;
}

void cube(char * out,void * in){
    if(strcmp(in," ") == 0){
        sprintf(out,"%d",1);
        return;       
    }
    int num = atoi((char *)in);
    num = num*num*num;
    sprintf(out,"%d",num);
    return;
}

void hello(char * out,void * in){
    if(strcmp((char *)in,"hello") == 0){
        strcpy(out,"world");
    }
    else{
        strcpy(out,(char *)in);
    }
    return;
}

void pingpong(char * out,void * in){
    if(strcmp((char *)in," ") == 0){
        strcpy(out,"PingPong");
    }
    else{
        strcpy(out,(char *)in);
    }
    return ;
}

void prime(char * out,void * in){
    if(strcmp(in," ") == 0){
        strcpy(out,"False");
        return;       
    }
    int num = atoi((char *)in);
    for(int i = 2;i*i <= num;i++){
        if(num % i == 0){
            strcpy(out,"False");
            return;
        }
    }
    strcpy(out,"True");
    return;
}

void helloworld(char * out,void * in){
    
    if(strcmp((char *)in," ") == 0){
        strcpy(out,"Hello");
    }
    else{
        sprintf(out,"Hello, %s",(char *)in);
    }
    return;
}

void fibonacci(char * out,void * in){
    if(strcmp(in," ") == 0){
        sprintf(out,"%d",1);
        return;
    }
    int num = atoi((char *)in);
    if(num < 1){
        strcpy(out,"Negative term error");
        return;
    }
    int nth = 0;
    int j = 1;
    for(int i = 0;i < num;i++){
        int k = j;
        j += nth;
        nth = k;
    }
    sprintf(out,"%d",nth);
    return;
}