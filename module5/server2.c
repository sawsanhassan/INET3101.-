#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>

int main(int argc, char const* arg[])
{

    int serverSocketID = socket(AF_INET, SOCK_STREAM, 0);

    char serverMsg[255] = "Server -> Client: Hello Client";

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocketID, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

    printf("Listening for Connections\n");
    
    listen(serverSocketID, 1);

    while(1) {
        printf("Waiting for next request from Client\n");
        
        int clientSocket = accept(serverSocketID, NULL, NULL);


        send(clientSocket, serverMsg, sizeof(serverMsg), 0);

        printf("Responded to client request!\n");
    }

    return 0;

}
