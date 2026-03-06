#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include "tftp.h"

int sockfd;
struct sockaddr_in server;
socklen_t len = sizeof(server);


int main() 
{
    int choice;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    while(1) 
    {
        printf("\n----TFTP CLIENT----\n");
        printf("1.CONNECT\n2.PUT\n3.GET\n4.MODE\n5.EXIT\n");

        printf("Enter your choice : ");
        scanf("%d",&choice);

        switch(choice) 
        {
            case 1:
                connect_server();
                break;

            case 2:
                put_file();
                break;

            case 3:
                get_file();
                break;

            case 4:
                change_mode();
                break;

            case 5:
                close(sockfd);
                exit(0);

            default :
                printf("Invalid option\n");
        }
    }
}

//function definitions
void connect_server()
{
    char ip[50];

    printf("Enter Server IP: ");
    scanf("%s",ip);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(ip);

    if(server.sin_addr.s_addr == INADDR_NONE)
    {
        printf("Invalid IP\n");
        exit(0);
    }

    printf("Connected\n");
}

void put_file()
{
    char filename[100];
    char buffer[B_LIMIT];
    int block=1;

    printf("Enter filename to upload: ");
    scanf("%s",filename);

    int fd = open(filename,O_RDONLY);

    if(fd < 0)
    {
        printf("File not found\n");
        return;
    }

    int opcode = htons(OPCODE_WRQ);

    sendto(sockfd,&opcode,sizeof(opcode),0,
          (struct sockaddr*)&server,len);

    sendto(sockfd,filename,strlen(filename)+1,0,
          (struct sockaddr*)&server,len);

    int n;

    while((n = read(fd,buffer,B_LIMIT)) > 0)
    {
        sendto(sockfd,buffer,n,0,
              (struct sockaddr*)&server,len);

        recvfrom(sockfd,&block,sizeof(block),0,
                (struct sockaddr*)&server,&len);

        printf("ACK %d received\n",block);

        if(n < B_LIMIT)
            break;

        block++;
    }

    close(fd);

    printf("Upload complete\n");
}

void get_file()
{
    char filename[100];
    char buffer[B_LIMIT];
    int block=1;

    printf("Enter filename to download: ");
    scanf("%s",filename);

    int opcode = htons(OPCODE_RRQ);

    sendto(sockfd,&opcode,sizeof(opcode),0,
          (struct sockaddr*)&server,len);

    sendto(sockfd,filename,strlen(filename)+1,0,
          (struct sockaddr*)&server,len);

    int fd = open(filename,O_CREAT|O_WRONLY|O_TRUNC,0644);

    int n;

    while(1)
    {
        n = recvfrom(sockfd,buffer,B_LIMIT,0,
                    (struct sockaddr*)&server,&len);

        write(fd,buffer,n);

        sendto(sockfd,&block,sizeof(block),0,
              (struct sockaddr*)&server,len);

        printf("Block %d received\n",block);

        if(n < B_LIMIT)
            break;

        block++;
    }

    close(fd);

    printf("Download complete\n");
}

void change_mode(void) 
{

}