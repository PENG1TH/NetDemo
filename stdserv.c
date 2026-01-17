/*
 * @Description: TCP Server - 标准I/O流套接字编程-服务器
 * 1、int socket (int dimain, int type, int protocol);
 * param in ：dimain: AF_INET(IPv4), AF_INET6(IPv6), AF_UNIX(UNIX本地通信)  指定哪种协议族进行通信
 * param in ：type: SOCK_STREAM(TCP), SOCK_DGRAM(UDP), SOCK_RAW(原始）通信的服务类型
 * param in ：protocol: IPPROTO_TCP, IPPROTO_UDP, IPPROTO_IP 具体协议，通常为0，因为前两个参数已经能够指定了协议
 * return: 成功返回socket描述符，失败返回-1
 * 
 * 2、int bind (int sockfd, const struct sockaddr * my_addr, socklen_t addrlen);
 * param in ：sockfd: 由socket函数返回的套接字描述符
 * param in ：my_addr: 本机地址信息
 * param in ：addrlen: 地址结构的长度
 * retunr: 成功返回0，失败返回-1
 * 
 * 3、int listen (int sockfd, int backlog);
 * param in ：sockfd: 由socket函数返回的套接字描述符
 * param in ：backlog: 指定内核为此套接字排队的最大连接个数
 * return: 成功返回0，失败返回-1
 * 
 * 4、int accept (int sockfd, struct sockaddr * cli_addr, socklen_t * addrlen);
 * param in ：sockfd: 由socket函数返回的套接字描述符
 * param out：cli_addr: 客户端的地址信息
 * param in/out：addrlen: 地址结构的长度
 * return: 成功返回新连接的套接字描述符，失败返回-1
 * 
 * @Author: yyp
 * @Date: 2025-08-31 18:28:03
 * @LastEditTime: 2025-08-31 22:11:40
 * @LastEditors: yyp
 */
#include<stdio.h>
#include<unistd.h>
#include<sys/time.h>
#define BUF_SIZE 1024

void error_handling(char * message);

int main(int argc, char *argv[])
{
	int serv_sock, clnt_sock;
	char message[BUF_SIZE];
	int str_len, i;
	
	struct sockaddr_in serv_adr;
	struct sockaddr_in clnt_adr;
	socklen_t clnt_adr_sz;
	FILE * readfp;
	FILE * writefp;
	
	if(argc != 2)
	{
		printf("Usage : %s <port>\n", argv[0]);
		exit(1);
	}
	
	/* 1、Create Socket */
	serv_sock = socket(PF_INET, SOCK_STREAM, 0);
	if(serv_sock == -1)
		error_handling("socket() error");
	
	memset(&serv_adr, 0, sizeof(serv_adr));
	serv_adr.sin_family = AF_INET;
	serv_adr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_adr.sin_port = htons(atoi(argv[1]));
	
	/* 2、Bind */
	if(bind(serv_sock, (struct sockaddr*)&serv_adr, sizeof(serv_adr)) == -1)
	{
		error_handling("bind() error");
	}
	
	/* 3、Listen */
	if(listen(serv_sock, 5))
	{
		error_handling("listen() error");		
	}
	
	clnt_adr_sz = sizeof(clnt_adr);
	for(i=0; i<5; i++)
	{
		/* 4、Accept */
		clnt_sock = accept(serv_sock, (struct sockaddr*)&clnt_adr, &clnt_adr_sz);
		if(clnt_sock == -1)
			error_handling("accept() error");
		else
			printf("Connectd client %d \n", i+1);
		
		/* 标准函数socket区别如下 */
		readfp = fdopen(clnt_sock, "r");
		writefp = fdopen(clnt_sock, "w");
		
		while(!feof(readfp))
		{
			fgets(message, BUF_SIZE, readfp);
			fputs(message, writefp);
			fflush(writefp);  
			//标准IO函数为了提高性能，内部提供额外的缓冲。因此若不调用fflush函数无法保证立即将数据传输到客户端
		}
		fclose(readfp);
		fclose(writefp);
	}
	close(serv_sock);
	return 0;
}

void error_handing(char *buf)
{
	fputs(buf, stderr);
	fputs('\n', stderr);
	exit(1);
}