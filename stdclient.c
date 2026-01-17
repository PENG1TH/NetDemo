/*
* stdclient.c
* 标准I/O流套接字编程-客户端
* 2025-08-31
*
*相关接口：
*1、int socket (int dimain, int type, int protocol);
*param[1]:domian: AF_INET(IPv4), AF_INET6(IPv6), AF_UNIX(UNIX本地通信)  指定哪种协议族进行通信
*param[2]:type: SOCK_STREAM(TCP), SOCK_DGRAM(UDP), SOCK_RAW(原始）通信的服务类型
*param[3]:protocol: IPPROTO_TCP, IPPROTO_UDP, IPPROTO_IP 具体协议，通常为0，因为前两个参数已经能够指定了协议
*return: 成功返回socket描述符，失败返回-1
*
*2、int connect (int sockfd, const struct sockaddr * serv_addr, socklen_t addrlen);
*param[1]: sockfd: 由socket函数返回的套接字描述符
*param[2]: serv_addr: 服务器的地址信息
*param[3]: addrlen: 服务器地址结构的长度
*return: 成功返回0，失败返回-1
* */

#include<stdio.h>
#include<unistd.h>
#include<sys/time.h>
#define BUF_SIZE 1024

void error_handling(char * message);

int main(int argc, char* argv[])
{
	int sock;
	char message[BUF_SIZE];
	int str_len;
	struct sockaddr_in serv_adr;
	FILE * readfp;
	FILE * writefp;

	if(argc != 3)
	{
		printf("Usage : %s <IP> <port>\n", argv[0]);
		exit(1);
	}
	
	/* 1、Create Socket */
	sock = socket(PF_INET, SOCK_STREAM, 0);
	if(sock==-1)
	{
		error_handling("socket() error");
	}
	
	/* 2、Connect */
	memset(&serv_adr, 0, sizeof(serv_adr));
	serv_adr.sin_family = AF_INET;
	serv_adr.sin_addr.s_addr = inet_addr(argv[1]);
	serv_adr.sin_port = htons(atoi(argv[2]));
	if(connect(sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr)) == -1)
	{
		error_handling("connect() error!");
	}
	puts("Connectd ......");

	readfp = fdopen(sock, "r");
	writefp = fdopen(sock, "w");
	while(1)
	{
		fputs("Input message(Q to quit): ", stdout);
		fgets(message, BUF_SIZE, stdin);
		if(!strcmp(message, "q\n") || !strcmp(message,"Q\n"))
		{
			break;
		}
		
		fputs(message, writefp)
		fflush(writefp);  //fflush函数保证立即将数据传输出去
		fgets(message, BUF_SIZE, readfp);
		printf(" Message from server: %s", message);
	}
	fclose(writefp);
	fclose(readfp);

	return 0;
}

void error_handing(char *message)
{
	fputs(buf, stderr);
	fputs('\n', stderr);
	exit(1);
}