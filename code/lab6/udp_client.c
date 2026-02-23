#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>


#define BUFLEN 512
#define PORT 8882

typedef struct packet1{
    int sq_no;
}ACQ_PQT;

typedef struct packet2{
    int sq_no;
    char data[BUFLEN];
}DATA_PKT;


void die (char* s ){
    perror(2);
    exit(1);
}


int main (void)
{
    struct sockaddr_in si_other;
    int s,i,slen  = sizeof(si_other);
    char buf[BUFLEN];
    char message[BUFLEN];

    DATA_PKT send_pkt;
    ACQ_PQT rcv_pkt;

    if((s = socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP)) == -1){
        die("socket");
    }

    memset((char *) &si_other,0,sizeof(si_other));

    si_other.sin_family = AF_INET;
    si_other.sin_port  = htons(PORT);
    si_other.sin_addr.s_addr = inet_addr("127.0.0.1");

    int state  = 0;

    while(1){
        switch(state){
            case 0:
                    printf("Enter message 0");
                    send_pkt.sq_no = 0;
                    fgets(send_pkt.data,sizeof(send_pkt),stdin);
                    if(sendto(s,&send_pkt,sizeof(send_pkt),0,(struct sockaddr_in *)&si_other,slen)==-1){
                        die("sendto");
                    }
                    state  = 1;
                    break;
            case 1:
                    if(recvfrom(s,&rcv_pkt,sizeof(rcv_pkt),0,(struct sockaddrr_in *)&si_other,&slen) ==-1){
                        die("recvform()");
                    }

                    if(rcv_pkt.sq_no == 0){
                        printf("Reciecved ack seq _no %d \n",rcv_pkt.sq_no);
                        state = 2;

                        break;
                    }
            case 2:
                    printf("Enter message 0");
                    send_pkt.sq_no = 1;
                    fgets(send_pkt.data,sizeof(send_pkt),stdin);
                    if(sendto(s,&send_pkt,sizeof(send_pkt),0,(struct sockaddr_in *)&si_other,slen)==-1){
                        die("sendto");
                    }
                    state  = 3;
                    break;
            case 3:
                    if(recvfrom(s,&rcv_pkt,sizeof(rcv_pkt),0,(struct sockaddrr_in *)&si_other,&slen) ==-1){
                        die("recvform()");
                    }

                    if(rcv_pkt.sq_no == 1){
                        printf("Reciecved ack seq _no %d \n",rcv_pkt.sq_no);
                        state = 0;

                        break;
                    }
            
        }   
    }
    close(s);
    return 0;
}