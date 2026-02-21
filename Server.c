#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>

#define PORT 8080
#define resposta "HTTP/1.1 200 OK\r\n Content type: text/plain\r\n Content-lenght: 12\r\n\r\n Olá Mundo!"


void* ThreadServer(void* arg);

int main(){
    
    // Ponto de Comunicação
    int server = socket(AF_INET, SOCK_STREAM, 0);

    if(server == -1){
    perror("socket creation failed");
    exit(EXIT_FAILURE);
    }

    // Endereço da rede ipv4
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;

    address.sin_port = htons(8080); //Numero da porta e ordem de bytes da rede

    
    // Vincula o socket a um Endereço
    int Bind = bind(server,(struct sockaddr *) &address, addrlen);

    if(Bind < 0){
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    // Pronto para aceitar conexões e requests
    int Listen = listen(server, 10);

    if(Listen < 0){
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    // Aceita a conexão
    while(true){
    int aceita = accept(server, (struct sockaddr *) &address, &addrlen);

    int* ptr_ac = malloc(sizeof(int)); 

    if(ptr_ac != NULL){
        *ptr_ac = aceita;
    }

    // Confirmação da conexão
    if(aceita < 0){
        printf("Ops! conexão não aceita");
            continue;
    }
    
    //Criando as Threads
    pthread_t threadId;
    
    pthread_create(&threadId, NULL, ThreadServer, (void*)ptr_ac);

    pthread_detach(threadId);

}

        return 0;
}

void* ThreadServer(void* arg){

    //Extrai o socket e limpa o ponteiro
    int socketCliente = *(int*)arg;
    free(arg);

    char buffer[1024];
    
    read(socketCliente, buffer, 1024);
    int resp = send(socketCliente, resposta, strlen(resposta), MSG_NOSIGNAL);

     if(resp < 1){
        printf("Ouve um erro na conexão");
   }else if(resp < strlen(resposta)){
        printf("Erro no envio da mensagem");
   }
   
    close(socketCliente);
   
}