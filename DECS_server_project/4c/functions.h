#ifndef FUNCTIONS_H
#define FUNCTIONS_H

//INDEX CORRESPONDING TO URLS ARE DEFINED HERE
#define ROOT                 0
#define SQUARE               1
#define CUBE                 2
#define HELLO                3
#define PRIME                4
#define PINGPONG             5
#define ARITHMETIC_SQUARE    6
#define ARITHMETIC_CUBE      7
#define ARITHMETIC_PRIME     8
#define ARITHMETIC_FIBONACCI 9
#define HELLOWORLD           10

//LENGTH OF URL ARRAY
#define URLLEN               11

//URL TO VALUE MAPPING
struct map{
    char * url;
    int val;
};

//ARRAY TO STORE URL TO VALUE MAPPINGS
const struct map URL[] = {
    //URL                    //Value
    {"/"                     ,ROOT                  },
    {"/square"               ,SQUARE                },
    {"/cube"                 ,CUBE                  },
    {"/hello"                ,HELLO                 },
    {"/prime"                ,PRIME                 },
    {"/pingpong"             ,PINGPONG              },
    {"/arithmetic/square"    ,ARITHMETIC_SQUARE     },
    {"/arithmetic/cube"      ,ARITHMETIC_CUBE       },
    {"/arithmetic/prime"     ,ARITHMETIC_PRIME      },
    {"/arithmetic/fibonacci" ,ARITHMETIC_FIBONACCI  },
    {"/helloworld"           ,HELLOWORLD            }
};

#endif
