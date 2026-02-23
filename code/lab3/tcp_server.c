#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#define MAXPENDING 5
#define BUFFERSIZE 32 

int main (){
    int serverSocket  = socket(PF_INET,SOCK_STREAM,IPPROTO_TCP);
    
    
    if(sock==-1){
        perror("socket failed");
        exit(1);
    }
    else{
        printf("Socket Created\n");
    }

}