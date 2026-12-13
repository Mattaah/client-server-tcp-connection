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
		int cli_desc = socket(AF_INET,SOCK_STREAM,0);

		if (cli_desc == -1)
		{ printf("ERROR: not possible to create the file descriptor.\n"); }
		else
		{
			struct sockaddr_in server_addr = {AF_INET,htons(atoi(argv[2])),inet_addr(argv[1])};

			int ct_r = connect(cli_desc,(struct sockaddr *)&server_addr,sizeof(server_addr));
			if (ct_r == -1)
			{ printf("ERROR: not possible to establish a connection with the %s:%s server address.\n", argv[1],argv[2]); }  
			else
			{ 
				printf("CLIENT: successful connection.\n"); 
				if (argv[3][0] == '0')
				{
					// read from server
					char buff[100] = ""; int buff_len = 100;
					int rd_st = 0;

					rd_st = read(cli_desc,buff,buff_len);
					if (rd_st == -1)
					{ printf("ERROR: not possible to read in fd.\n"); }
					else
					{ printf("RESPONSE: %s\n", buff); }
				}
				else if (argv[3][0] == '1')
				{
					// send to server
					char *msg = "Hello, Server!"; int msg_len = strlen(msg);
					int sd_st = sendto(cli_desc,msg,msg_len,MSG_EOR,(struct sockaddr *)&server_addr,sizeof(server_addr));
					if (sd_st == -1)
					{ printf("ERROR: not possible to send the message to server.\n"); }
					else
					{ printf("WRITTEN: %d bytes\n", sd_st); } 
				}
			}	
			
			int close_st = shutdown(cli_desc,SHUT_RDWR);
			if (close_st == -1)
			{ printf("ERROR: something wrong trying to close the socket.\n"); }
		}	
	   }

	return (0);
}

