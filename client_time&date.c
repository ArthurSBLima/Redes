# include <stdio.h> 
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main(){
int clientSocket;
char ip[64] = "";
struct sockaddr_in servidor;
ssize_t n;

memset(ip, 0, sizeof(ip));

printf("Asseguir, digite o IP do servidor: ");
if(scanf("%63s", ip) != 1){
    printf("Putz, erro ao ler o IP!\n");
    return 1;
}

clientSocket = socket(AF_INET, SOCK_STREAM, 0);
char buffer[256];   

memset(&servidor, 0, sizeof(servidor));
servidor.sin_family = AF_INET;
servidor.sin_port = htons(7658);    

if(inet_pton(AF_INET, ip, &servidor.sin_addr) <=0){
    printf("Putz, parece que o IP é inválido!");
    close(clientSocket);
    return 1;
}

if(connect(clientSocket, (struct sockaddr*)&servidor, sizeof(servidor)) < 0){
        perror("conectado");
        close(clientSocket);
        return 1;
}

printf("Cliente conectado! ");

n = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if(n <= 0){
        perror("recebido");
        close(clientSocket);
        return 1;
    }

buffer[n] = '\0';
printf("Conexão printou o tempo: %s", buffer);

close(clientSocket);
return 0;
}