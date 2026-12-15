#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFF_SIZE 100

char *process()
{
	char *str = NULL;
	str = (char *)calloc(100,sizeof(char));
	if (str)
	{
		scanf(" %[^\n]", str);
		getchar();
	}

	return (str);
}

void clear_buffer(char *buff, int length)
{
	memset(buff,' ',(length-1)*sizeof(char));
	buff[length-1] = '\0'; 
}

// observation: there is too much indentation, but because my preference is to use elses than returns.
//              Feel free to change the code. 

int main(int argc, char **argv)
{
	   if (argc != 4)
	   { printf("3 arguments: IP address | port | '0' (just write), '1' (just read) or '2' (default: write and read)\n"); }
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

								int rd_st = 0, wr_st = 0;
								char buff[BUFF_SIZE] = "", buff_len = 0;
								bool flag = true;

								if (argv[3][0] == '2')
								{
									int c = 0;
									// default behavior
									while (flag && c < 2)
									{
										clear_buffer(buff,BUFF_SIZE);

										rd_st = read(cli_desc,buff,BUFF_SIZE);			
										if (rd_st == -1)
										{ printf("ERROR: not possible to read client message.\n"); }
										else
										{
											printf("RESPONSE: %s\n", buff);
											
											clear_buffer(buff,BUFF_SIZE);

											printf("MSG: ");
											strcpy(buff,process());
											buff_len = strlen(buff);	

											wr_st = write(cli_desc,buff,buff_len); 
											if (wr_st == -1)
											{ printf("ERROR: not possible to write from fd.\n"); }
											else
											{ printf("WRITTEN: %d byte(s)\n", wr_st); }
										}
										printf("\n");
										//c = c+1;
									}
								}
								else if (argv[3][0] == '0')
								{
									// write to client
									while (flag)
									{
										clear_buffer(buff,BUFF_SIZE);

										printf("MSG: ");
										strcpy(buff,process());
										buff_len = strlen(buff);

										wr_st = write(cli_desc,buff,buff_len);
										if (wr_st == -1)
										{ printf("ERROR: not possible to write from fd.\n"); }
										else
										{ printf("WRITTEN: %d byte(s)\n", wr_st); }
										printf("\n");
									}
								}
								else if (argv[3][0] == '1')
								{
									// read from client
									while (flag)
									{	
										clear_buffer(buff,BUFF_SIZE);
										
										rd_st = read(cli_desc,buff,buff_len);
										if (rd_st == -1)
										{ printf("ERROR: not possible to read client message.\n"); }
										else
										{ printf("RESPONSE: %s\n", buff); }
										printf("\n");
									}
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

