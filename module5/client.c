#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int main(int argc, char const* arg[])
{
    // create server socket 
    int serverSocketID = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocketID == -1) {
        perror("socket");
        return 1;
    }

    // define server address
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9001);
    serverAddr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    int connectStatus = connect(serverSocketID, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    if (connectStatus == -1) {
        perror("connect");
        close(serverSocketID);
        return 1;
    }

    char requestedFile[256];

    printf("Enter the filename: ");
    if (fgets(requestedFile, sizeof(requestedFile), stdin) == NULL) {
        fprintf(stderr, "Error: Could not read the filename.\n");
        close(serverSocketID);
        return 1;
    }

    requestedFile[strcspn(requestedFile, "\r\n")] = '\0';

    // Send the filename, including its ending '\0', to the server.
    size_t filenameLength = strlen(requestedFile) + 1;
    size_t totalSent = 0;
    while (totalSent < filenameLength) {
        ssize_t bytesSent = send(serverSocketID, requestedFile + totalSent,
                                 filenameLength - totalSent, 0);
        if (bytesSent <= 0) {
            if (bytesSent == -1) {
                perror("send");
            } else {
                fprintf(stderr, "Error: Connection closed while sending the filename.\n");
            }
            close(serverSocketID);
            return 1;
        }
        totalSent += (size_t)bytesSent;
    }

    // Receive the file in chunks. The server limits files to 2048 bytes.
    char serverMsg[2049];
    size_t totalReceived = 0;
    ssize_t bytesReceived;
    int fileTooLarge = 0;

    while ((bytesReceived = recv(serverSocketID,
                                 serverMsg + totalReceived,
                                 sizeof(serverMsg) - 1 - totalReceived,
                                 0)) > 0) {
        totalReceived += (size_t)bytesReceived;
        if (totalReceived == sizeof(serverMsg) - 1) {
            char extraByte;
            bytesReceived = recv(serverSocketID, &extraByte, 1, 0);
            if (bytesReceived == -1) {
                perror("recv");
                close(serverSocketID);
                return 1;
            }
            if (bytesReceived > 0) {
                fileTooLarge = 1;
            }
            break;
        }
    }

    if (bytesReceived == -1) {
        perror("recv");
        close(serverSocketID);
        return 1;
    }

    if (fileTooLarge) {
        fprintf(stderr, "Error: The file is larger than 2048 bytes.\n");
    } else if (totalReceived == 0) {
        fprintf(stderr, "No file data received. The file may be missing, empty, "
                        "or larger than 2048 bytes.\n");
    } else {
        serverMsg[totalReceived] = '\0';
        printf("%s", serverMsg);
    }

    close(serverSocketID);
    
    return 0;

}
