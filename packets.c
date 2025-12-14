#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/errno.h>
#include <sysexits.h>
#include <string.h>
#include <netinet/ip.h>

int createRandomSock(){
    
    int sock = socket(AF_PACKET, SOCK_RAW, htons(3));

    return sock;

}

int runSniffer() {

     int sock = createRandomSock();

    if (sock < 0){

        puts("Error creating socket\n");
        printf("ERROR: %s\n", strerror(errno));
        exit(EXIT_FAILURE);

    }

    uint8_t sockBuf[65535];

    ssize_t bytes = recv(sock, sockBuf, (size_t) 65535, 0); 

    if (bytes < 0){

        puts("Error loading bytes\n");
        printf("ERROR: %s\n", strerror(errno));
        exit(EXIT_FAILURE);

    }

    struct iphdr *ipHeader = (struct iphdr*) sockBuf;

    switch(ipHeader->protocol) {

        case 17: 
            
            struct in_addr ipStruct;

            ipStruct.s_addr = ipHeader->saddr;

            char hostName[256];

            struct sockaddr_in ipInfo;
            
            printf("TCP/UDP packet - IP: %s\n", inet_ntoa(ipStruct));

            for(int i = 0; i < 2500; i++ ){

			    printf("%02x ", sockBuf[i]);

                if (i == 2499){

                    puts("\n");

                }

		    }
            memset(sockBuf, 00, 65535);

            break;

        default:
            
            memset(sockBuf, 00, 65535);
            break;

    }

    shutdown(sock, SHUT_RDWR);

    close(sock);

    return 0;

}

int main() {

   int run = 1;

   while(run == 1){

        runSniffer();

   }

   return 0;

}
