#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// observation: there is too much indentation, but because my preference is to use elses than returns.
//              Feel free to change the code. 

int main(int argc, char **argv)
{
	   if (argc != 4)
	   { printf("3 arguments: IP address, port, '1' to send or '0' to receive\n"); }
	   else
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
				server_addr->sin_port        = htons(atoi(argv[2]));
				server_addr->sin_addr.s_addr = inet_addr(argv[1]); //htonl(INADDR_ANY);

				int resp = bind(srv_desc,(struct sockaddr *)server_addr,sizeof(*server_addr));
				if (resp == -1)
				{ printf("ERROR: not possible to bind an address to the created socket.\n"); }
				else
				{
					int ls_num = listen(srv_desc,5);
					if (ls_num == -1)
					{ printf("ERROR: not possible to listen the file descriptor.\n"); }
					else
					{
						struct sockaddr_in *cli_addr = NULL;
						cli_addr = calloc(1,sizeof(struct sockaddr_in));
						if (cli_addr)
						{
							int cli_len = sizeof(*cli_addr);

							int cli_desc = accept(srv_desc,(struct sockaddr *)cli_addr,&cli_len);
							if (cli_desc == -1)
							{ printf("ERROR: not possible to accept the client\n"); }
							else
							{ 
								printf("SERVER: successful connection.\n");
								if (argv[3][0] == '1')
								{
									// send to client
									char *buff = "Hello, Client!"; int buff_len = strlen(buff);
									int wr_st = 0;

									wr_st = write(cli_desc,buff,buff_len);
									if (wr_st == -1)
									{ printf("ERROR: not possible to write from fd.\n"); }
									else
									{ printf("WRITTEN: %d bytes\n", wr_st); }
								}
								else if (argv[3][0] == '0')
								{
									// read from client
									char buff[100] = ""; int buff_len = 100;
									int rd_st = read(cli_desc,buff,buff_len);
									if (rd_st == -1)
									{ printf("ERROR: not possible to read client message.\n"); }
									else
									{ printf("RESPONSE: %s\n", buff); }
								}
							}
						}
					}
				}
			}

			int close_st = shutdown(srv_desc,SHUT_RDWR);
			if (close_st == -1)
			{ printf("ERROR: something wrong trying to close the socket.\n"); }
		}	
	   }

	return (0);
}

