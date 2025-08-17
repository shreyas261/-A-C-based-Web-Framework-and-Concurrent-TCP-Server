#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include "civetweb.h"
#include "functions.h"
#include "functionslist.h"

struct trie{
    struct trie * child[27];
    bool end;
    int val;
};

typedef struct trie Trie;

//Global Variables
Trie * rootNode;

//Function Declarations
int parse_url(const char * ); 
void parse_input(char * ,const char * );
int request_handler(struct mg_connection * , void * );
Trie * createTrieNode();
Trie * insertURL(const char *,int );
int getVal(const char *);
void fill( );

// Main function
int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <port> <threads>\n", argv[0]);
        return 69;
    }

    const char *port = argv[1];

    struct mg_context *ctx;
    struct mg_callbacks callbacks;

    memset(&callbacks, 0, sizeof(callbacks));

    rootNode = createTrieNode();
    fill();
    ctx = mg_start(&callbacks, 0, (const char*[]) { "listening_ports", port, "num_threads", argv[2], NULL });

    if (ctx == NULL) {
        printf("Failed to start server on port %s\n", port);
        return 69;
    }

    mg_set_request_handler(ctx, "/", request_handler, 0);
    
    printf("Server started on port %s\n", port);
    getchar();  // Wait until user hits Enter

    mg_stop(ctx);
    return 0;
}


//Function Definations
int parse_url(const char *url) {
    for(int i = 0;i < URLLEN;i++){
        if(strcmp(URL[i].url,url) == 0){
            return URL[i].val;
        }
    }
    return -1;
}


void parse_input(char * in,const char * query){
    if(query == NULL){
        strcpy(in," ");
        return;
    }
    if(strlen(query) < 4){
        strcpy(in,"err");
    }
    else{
        char *end;
        char check[4] = {query[0],query[1],query[2],query[3]};
        if(strcmp(check,"num=") != 0){
            strcpy(in,"err");
            return;
        }
        
        long value = strtol(query + 4, &end, 10); 
        if (end == query + 4 || *end != '\0' || errno == ERANGE){
            strcpy(in,"err");
        }
        else{
            strcpy(in,query + 4);
        }

    }
    return;
}




int request_handler(struct mg_connection *conn, void *ignored) {
    const struct mg_request_info *req_info = mg_get_request_info(conn);
    char * out = (char *)malloc(100*sizeof(char));
    char * in = (char *)malloc(50*sizeof(char));

    //Use This For Normal Implementation
    // int function_index = parse_url(req_info -> uri);

    //Use This For Trie(Prefix Tree or Prefix Search Tree)
    int function_index = getVal(req_info -> uri);

    if(function_index == 3 || function_index == 5 || function_index == 10){
        const char * query = req_info -> query_string;
        if(query == NULL){
            strcpy(in," ");
        }
        else{
            if(strlen(query) < 4){
                strcpy(in,"err");   
            }
            else{
                char *end;
                char check[4] = {query[0],query[1],query[2],query[3]};
                if(strcmp(check,"str=") != 0){
                    strcpy(in,"err");
                }
                else{
                    strcpy(in,query + 4);
                }
            }
        }
    }
    else if(function_index != -1 && function_index != 0){
        parse_input(in,req_info -> query_string);
    }
    else if(function_index != 0){
        strcpy(in,"err");
    }
    else{
        if(req_info -> query_string != NULL){
            strcpy(in,"err");
        }
    }

    if(function_index == -1 || strcmp(in,"err") == 0){
        mg_printf(conn, "HTTP/1.1 404 Not Found\r\nContent-Type: text/plain\r\n\r\nURL Format Error\n");
        free(in);
        free(out);
        return 404;
    }
    function_list[function_index](out,in);
    mg_printf(conn, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n %s\n",out);
    free(in);
    free(out);
    return 200;
}

Trie * createTrieNode(){
    Trie * Node = (Trie *)malloc(sizeof(Trie));
    if(Node == NULL){
        return NULL;
    }
    for(int i = 0;i < 27;i++){
        Node -> child[i] = NULL;
    }
    Node -> end = false;
    Node -> val = -1;
    return Node;
}

Trie * insertURL(const char * str,int val ){
    Trie * curr = rootNode;
    for(int i = 0;str[i] != '\0';i++){
        if(str[i] == '/'){
            if(curr -> child[26] == NULL){
                curr -> child[26] = createTrieNode();
            }
            curr = curr -> child[26];
        }
        else{
            if(curr -> child[str[i] - 'a'] == NULL){
                curr -> child[str[i] - 'a'] = createTrieNode();

            }
            curr = curr -> child[str[i] - 'a'];
        }
    }
    curr -> end = true;
    curr -> val = val;
    return rootNode;
}

int getVal(const char * str){
    Trie * curr = rootNode;
    bool flag = false;
    
    for(int i = 0;str[i] != '\0';i++){
        if(str[i] == '/'){
            if(curr -> child[26] != NULL){
                curr = curr -> child[26];
            }
            else{
                flag = true;
                break;
            }

        }
        else{
            if(curr -> child[str[i] - 'a'] != NULL){
                curr = curr -> child[str[i] - 'a'];
            }
            else{
                flag = true;
                break;
            }
        }
    }

    if(flag || !curr -> end){
        return -1;
    }

    return curr -> val;
}

void fill( ){
    for(int i = 0;i < URLLEN;i++){
        rootNode = insertURL(URL[i].url,URL[i].val);
    }
}