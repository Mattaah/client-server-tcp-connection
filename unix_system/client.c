#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_ADDR "172.29.232.83"
#define PORT 8080

int main()
{
	int cli_desc = socket(AF_INET,SOCK_STREAM,0);

	if (cli_desc == -1)
	{ printf("ERROR: was not possible to create the file descriptor.\n"); }
	else
	{
		struct sockaddr_in server_addr = {AF_INET,htons(PORT),inet_addr(SERVER_ADDR) };

		int ct_r = connect(cli_desc,(struct sockaddr *)&server_addr,sizeof(server_addr));
		if (ct_r == -1)
		{ printf("ERROR: was not possible to establish a connection with the %s server.\n", SERVER_ADDR); }  
		else
		{ printf("CLIENT: successful connection.\n"); }
	}	


	return (0);
}

