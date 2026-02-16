#include <stdio.h>
#include <sys/socket.h> // for socket(), bind(), listen(), accept() connect() send() recv()
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#define BUFSIZE  32


int main (){
    //!  Socket Creation
    int sock = socket(PF_INET,SOCK_STREAM,IPPROTO_TCP);
    
    
    if(sock==-1){
        perror("socket failed");
        exit(1);
    }
    else{
        printf("Socket Created\n");
    }
    // ! Socket Address Assigning 
    struct sockaddr_in serverAddr;
    memset(&serverAddr,0,sizeof(serverAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(12345);
    serverAddr.sin_addr.s_addr = inet_addr("A.B.C.D");
    printf("Address Assigned\n");

    //!Connecting the socket to the address 
    int c  = connect(sock,(struct sockaddr*) &serverAddr,sizeof(serverAddr));
    
    printf("%d" ,c );
    if(c<0){
        printf("Error while estabilishing connection");
        exit(1);
    }
    printf("connection estabilished\n");


    printf("Enter the data you want to send the maxm lenght is 32 characters\n");
    char msg[BUFSIZE];
    gets(msg);
    
    int bytesSent = send(sock,msg,strlen(msg),0);

    if(bytesSent != len(msg)){
        perror("Error sending the files");
        exit(1);
    }

    printf("Data Sent");


    char recvBuffer[BUFSIZE];
    int bytesrecv = recv(sock,recvBuffer,BUFSIZE -1 ,0);
    if (bytesrecv <0){
        perror("BT in receviing the files ");
        exit(1);
    }

    printf("%s \n",recvBuffer);
    close(sock);
    






}