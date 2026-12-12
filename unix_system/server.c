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
	int srv_desc = socket(AF_INET,SOCK_STREAM,0);

	if (srv_desc == -1)
	{ printf("ERROR: was not possible to create the file descriptor.\n"); }
	else
	{ 
		struct sockaddr_in *server_addr = NULL;
		server_addr = calloc(1,sizeof(struct sockaddr_in));
		if (server_addr)
		{
			server_addr->sin_family      = AF_INET;
			server_addr->sin_port        = htons(PORT);
			server_addr->sin_addr.s_addr = inet_addr(SERVER_ADDR); //htonl(INADDR_ANY);

			int resp = bind(srv_desc,(struct sockaddr *)server_addr,sizeof(*server_addr));
			if (resp == -1)
			{ printf("ERROR: was not possible to bind an address to the created socket.\n"); }
			else
			{
				int ls_num = listen(srv_desc,5);
				if (ls_num == -1)
				{ printf("ERROR: was not possible to listen the file descriptor.\n"); }
				else
				{
					struct sockaddr_in *cli_addr = NULL;
					cli_addr = calloc(1,sizeof(struct sockaddr_in));
					if (cli_addr)
					{
						int cli_len = sizeof(*cli_addr);

						int cli_desc = accept(srv_desc,(struct sockaddr *)cli_addr,&cli_len);
						if (cli_desc == -1)
						{ printf("ERROR: was not possible to accept the client\n"); }
						else
						{ printf("SERVER: successful connection.\n"); }
					}
				}
			}
		}
	}	

	return (0);
}

