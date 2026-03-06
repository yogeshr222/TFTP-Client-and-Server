#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include "tftp.h"

int main()
{
    int sockfd;
    struct sockaddr_in server,client;
    socklen_t len = sizeof(client);

    char filename[100];
    char buffer[B_LIMIT];
    int block;

    sockfd = socket(AF_INET,SOCK_DGRAM,0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd,(struct sockaddr*)&server,sizeof(server));

    printf("TFTP Server Running...\n");

    while(1)
    {
        int opcode;

        recvfrom(sockfd,&opcode,sizeof(opcode),0,
                (struct sockaddr*)&client,&len);

        opcode = ntohs(opcode);

        /* PUT REQUEST */
        if(opcode == OPCODE_WRQ)
        {
            recvfrom(sockfd,filename,sizeof(filename),0,
                    (struct sockaddr*)&client,&len);

            printf("Receiving file: %s\n",filename);

            int fd = open(filename,O_CREAT|O_WRONLY|O_TRUNC,0644);

            block = 1;

            while(1)
            {
                int n = recvfrom(sockfd,buffer,B_LIMIT,0,
                                (struct sockaddr*)&client,&len);

                if(n <= 0)
                    break;

                write(fd,buffer,n);

                sendto(sockfd,&block,sizeof(block),0,
                       (struct sockaddr*)&client,len);

                if(n < B_LIMIT)
                    break;

                block++;
            }

            close(fd);
            printf("File received successfully\n");
        }

        /* GET REQUEST */
        else if(opcode == OPCODE_RRQ)
        {
            recvfrom(sockfd,filename,sizeof(filename),0,
                    (struct sockaddr*)&client,&len);

            printf("Sending file: %s\n",filename);

            int fd = open(filename,O_RDONLY);

            if(fd < 0)
            {
                printf("File not found\n");
                continue;
            }

            block = 1;
            int n;

            while((n = read(fd,buffer,B_LIMIT)) > 0)
            {
                sendto(sockfd,buffer,n,0,
                       (struct sockaddr*)&client,len);

                recvfrom(sockfd,&block,sizeof(block),0,
                        (struct sockaddr*)&client,&len);

                if(n < B_LIMIT)
                    break;
            }

            close(fd);

            printf("File sent successfully\n");
        }
    }

    close(sockfd);
}