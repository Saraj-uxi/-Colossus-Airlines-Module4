\# Module 5 - Client and Server Networking in C



\## Problem Statement



The goal of this assignment was to create a client and server using C programming. The client requests a file by entering its name and the server sends back the contents of that file. The program also needs to handle invalid filenames, missing files and files that exceed 2048 characters.



\## Describe the Solution



For this assignment, I created two separate programs called server.c and client.c. I used TCP sockets to allow both programs to communicate through port 8080.



I opened two PowerShell windows and used Ubuntu through WSL to run both programs. I started the server first and then ran the client in the second window.



I created a text file called sample.txt to test the connection. Once I entered the filename, the client received and displayed the contents of the file.



I also tested how the program handles errors by requesting a missing file, entering an invalid filename and creating a file containing more than 2048 characters.



For the bonus feature, I included signal handling so the server can shut down properly when Ctrl+C is pressed.



\## Pros and Cons of My Solution



\### Pros



\- The program is simple to use.

\- It handles missing files and invalid filenames.

\- It checks the file size before sending the contents.

\- The server can handle multiple requests one at a time.

\- The server supports graceful shutdown.



\### Cons



\- The program only supports ASCII text files.

\- Files cannot exceed 2048 characters.

\- The server handles one client at a time.

\- Both programs run on the same computer.

\- The communication is not encrypted.



\## Screenshots



\### Screenshot 1 - Successful File Transfer



!\[Successful file transfer](screenshot1.png)



\### Screenshot 2 - Error Handling



!\[Error handling](screenshot2.png)



\### Screenshot 3 - Graceful Server Shutdown



!\[Server shutdown](screenshot3.png)

