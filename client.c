/*./client serv_ip serv_port */
#include"net.h"

void usage(char *s)
{
	printf("\n%s serv_ip serv_port", s)
	printf("\n\t serv_ip: server ip address")
	printf("\n\t serv_port:server port(>5000)\n\n");
}

int main(int argc, char **argv)
{
	int fd = -1;
	int port = -1;
	struct sockaddr_in sin;
	
	if(argc != 3)
	{
		usage(argv[0]);
		exit(1);	
	}
	
	/*1.创建socket fd*/
	if((fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
	{
		perror("socket");
		exit(1);
	}
	
	port = atoi(argv[2]);
	if(port < 5000)
	{
		usage(argv[0]);
		exit(1);
	}
	
	/*2.connect*/
	/*2.1 初始化结构体*/
	bzero(&sin, sizeof(sin));

	sin.sin_family = AF_INET;        
	sin.sin_port = htons(SERV_PORT);
#if 1   
	sin.sin_addr.s_addr = inet_addr(SERV_IP_ADDR);
#else   
	if( inet_pton(AF_INET, SERV_IP_ADDR, (void *)&sin.sin_addr.s_addr) != 1)
	{
		perror("inet_pton");
		exit(1);			
	}
#endif
	/*2.2 connect*/
	if(connect(fd, (struct sockaddr *)&sin, sizeof(sin)) < 0)
	{
		perror("connect")
		exit(1);
	}
	printf("Client starting...\n");
	
	/*3.读写数据*/
	char buf[BUFSIZ]
	int ret = -1;
	while(1)
	{
		bzero(buf, BUFSIZ);
		if(fgets(buf, BUFSIZ-1, stdin) == NULL)
			continue;
		do{	
	        	ret = write(fd, buf, strlen(buf));
		}while(ret < 0 && EINTR == errno);

		if(!strncasecmp(buf, QUIT_STR, strlen(QUIT_STR)))
		{
			printf("Client is exiting!\n");
			break;
		}
		
	}

	/*4.关闭套接字*/
	close(fd)；
	
	return 0；
}
