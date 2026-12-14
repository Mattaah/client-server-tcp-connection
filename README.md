# Client-Server TCP connection in C

## Description 

The program in this repository aims to use both kernel (UNIX systems and Windows) implementation of TCP and IP protocol, and Berkeley Sockets algorithm to connect two machines via Internet for communication and data transfer each other, due C programming language does not have standard operations to manage this connection.

The C was used, and not other language or framework, for acquire comprehension about the mechanisms used to link two computers using the Internet and bring the knowledge to a low level. Furthermore, with that understanding, it's possible to implementating the Hyper Text Transfer Protocol (HTTP), because the standard protocol for secure requests between client and server using HTTP is the TCP.

Therefore, using C and the understanding behind network protocols, and its working, is fundamental to clarify the functionalities who are abstracted away on cotidian.    

![berkeley-sockets-scheme](readme_doc/berkeley-scheme.png)

## How to install and run

## Versions (UNIX and Windows OS)

### UNIX-based OS versions 

To run this project on UNIX systems, clone this repository and execute the files in 'unix_system' directory. You will use that version because it use UNIX based Operating System logic, where C headers refer to the UNIX kernel implementation of TCP/IP protocols, Berkeley Socket algorithm and others auxiliar functions.

### Windows OS versions *(soon)*

To run this project on Windows, clone this repository and execute the files in 'windows' directory. You need to use this version because the C headers implementations differentiate between Operating Systems, even the models implementation (TCP/IP and Berkeley Sockets) be almost the same.

## Tasks

[ ] Implement HTTP protocol functions to use with the TCP connection.                          

[ ] Integrate database (DBMS or from scratch). 

[ ] Implement Create, Read, Update and Delete (CRUD) functions to use with TCP, db and HTTP.
   
