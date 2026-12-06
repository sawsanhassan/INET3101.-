
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char const* arg[])
{
   
    int serverSocketID = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocketID == -1) {
        printf("Error creating server socket.\n");
        return 1;
    }

    char requestedFile[256];

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocketID, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        printf("Error binding server.\n");
        close(serverSocketID);
        return 1;
    }

    printf("Listening for Connections\n");

    listen(serverSocketID, 1);

    int clientSocket = accept(serverSocketID, NULL, NULL);

    if (clientSocket == -1) {
        printf("Error accepting connection.\n");
        close(serverSocketID);
        return 1;
    }

    int dataresults = recv(clientSocket, requestedFile, sizeof(requestedFile) - 1, 0);

    if (dataresults <= 0) {
        printf("Error receiving filename.\n");
        close(clientSocket);
        close(serverSocketID);
        return 1;
    }

    requestedFile[dataresults] = '\0';

    FILE *openedfile = fopen(requestedFile, "r");

    if (openedfile == NULL) {
        char errorMessage[] = "Error: File not found.\n";
        printf("%s", errorMessage);
        send(clientSocket, errorMessage, strlen(errorMessage), 0);
        close(clientSocket);
        close(serverSocketID);
        return 1;
    }

    fseek(openedfile, 0, SEEK_END);
    long fileSize = ftell(openedfile);
    rewind(openedfile);

    if (fileSize > 2048) {
        char errorMessage[] = "Error: File is too large.\n";
        printf("%s", errorMessage);
        send(clientSocket, errorMessage, strlen(errorMessage), 0);
        fclose(openedfile);
        close(clientSocket);
        close(serverSocketID);
        return 1;
    }

    char fileData[2049];
    size_t totalRead = fread(fileData, 1, fileSize, openedfile);

    fileData[totalRead] = '\0';

    int datatrack = 0;

    while (datatrack < totalRead) {
        int dataresults = send(clientSocket, fileData + datatrack, totalRead - datatrack, 0);

        if (dataresults <= 0) {
            printf("Error sending file.\n");
            break;
        }

        datatrack = datatrack + dataresults;
    }

    fclose(openedfile);
    close(clientSocket);
    close(serverSocketID);

    printf("Responded to client request!\n");

    return 0;
}
