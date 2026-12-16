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

#define WRITE_READ '2'
#define WRITE      '0'
#define READ       '1'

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
	if (length > 0)
	{
		memset(buff,' ',(length-1)*sizeof(char));
		buff[length-1] = '\0';
	}
}

// observation: there is too much indentation, but because my preference is to use elses than returns.
//              Feel free to change the code.

int main(int argc, char **argv)
{
	   if (argc != 4)
	   { printf("3 arguments: IP address | port | '0' (just write), '1' (just read) or '2' (default: write and read)\n"); } 
	   else
	   {
		int cli_desc = socket(AF_INET,SOCK_STREAM,0);
		if (cli_desc == -1)
		{ printf("ERROR: not possible to create the file descriptor.\n"); }
		else
		{
			struct sockaddr_in server_addr = {AF_INET,htons(atoi(argv[2])),inet_addr(argv[1])};

			printf("waiting server accept...\n\n");
			int ct_r = connect(cli_desc,(struct sockaddr *)&server_addr,sizeof(server_addr));
			if (ct_r == -1)
			{ printf("ERROR: not possible to establish a connection with the %s:%s server address.\n", argv[1],argv[2]); }  
			else
			{ 
				printf("CLIENT: successful connection.\n");

				char buff[100] = ""; int buff_len = 0; 
				int rd_st = 0, wr_st = 0; 
				bool flag = true;

				if (argv[3][0] == WRITE_READ)
				{
					while (flag)
					{
						clear_buffer(buff,buff_len);

						printf("MSG: ");
						strcpy(buff,process());
						buff_len = strlen(buff);

						if (strcmp(buff,"close") == 0)
						{
							int close_st = close(cli_desc);
							if (close_st == -1)
							{ printf("ERROR: something wrong trying to close the socket.\n"); }
							flag = false;
						}
						else
						{
							wr_st = sendto(cli_desc,buff,buff_len,MSG_EOR,(struct sockaddr *)&server_addr,sizeof(server_addr));
							if (wr_st == -1)
							{ printf("ERROR: not possible to write the message to server.\n"); }
							else
							{ 
								printf("WRITTEN: %d byte(s)\n\n", wr_st); 
							
								clear_buffer(buff,buff_len);

								printf("waiting response...\n");
								rd_st = read(cli_desc,buff,BUFF_SIZE);
								if (rd_st == -1)
								{ printf("ERROR: not possible to read server response.\n"); }
								else
								{ printf("RESPONSE: %s\n", buff); }
							} 
							printf("\n");
						}
					}
				}
				else if (argv[3][0] == WRITE)
				{
					// write to server
					while (flag)
					{	
						clear_buffer(buff,BUFF_SIZE);

						printf("MSG: ");
						strcpy(buff,process());
						buff_len = strlen(buff);

						wr_st = sendto(cli_desc,buff,buff_len,MSG_EOR,(struct sockaddr *)&server_addr,sizeof(server_addr));
						if (wr_st == -1)
						{ printf("ERROR: not possible to write the message to server.\n"); }
						else
						{ printf("WRITTEN: %d byte(s)\n", wr_st); } 
						printf("\n");
					}
				}
				else if (argv[3][0] == READ)
				{
					// read from server
					while (flag)
					{
						clear_buffer(buff,BUFF_SIZE);

						rd_st = read(cli_desc,buff,BUFF_SIZE);
						if (rd_st == -1)
						{ printf("ERROR: not possible to read in fd.\n"); }
						else
						{ printf("RESPONSE: %s\n", buff); }
						printf("\n");
					}
				}
			}	
		}	
	   }

	return (0);
}

