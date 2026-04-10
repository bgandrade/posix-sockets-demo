#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/*
 * BACKLOG_MAX:
 * Número máximo de conexões pendentes na fila do listen().
 * O valor 5 é adequado para exemplo didático e evita fila grande desnecessária.
 */
#define BACKLOG_MAX 5

/*
 * BUFFER_SIZE:
 * Tamanho máximo de dados lidos por mensagem.
 * 128 bytes mantém o exemplo simples, com consumo de memória baixo.
 */
#define BUFFER_SIZE 128

/*
 * EXIT_MESSAGE:
 * Comando textual usado pelo cliente para sinalizar encerramento da sessão.
 */
#define EXIT_MESSAGE "#sair"

/* Exibe uma mensagem de erro do sistema e termina o programa. */
static void msg_err_exit(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

/*
 * Exibe uma mensagem de validação e termina o programa.
 *
 * Esse caminho é usado quando a falha não vem diretamente de uma syscall
 * e, portanto, não deve depender de errno/perror().
 */
static void validation_err_exit(const char *msg)
{
    fputs(msg, stderr);
    exit(EXIT_FAILURE);
}

int main(void)
{
    int local_socket = -1;
    int remote_socket = -1;
    struct sockaddr_in local_address;
    struct sockaddr_in remote_address;
    socklen_t remote_address_length = 0;
    /* recv() pode retornar quantidade de bytes ou -1 em caso de erro. */
    ssize_t message_length = 0;
    unsigned int input_port = 0;
    unsigned short local_port = 0;
    char remote_ip[INET_ADDRSTRLEN];
    char message[BUFFER_SIZE];
    int enable_reuse = 1;

    /* Cria o socket TCP que ficará escutando conexões na porta local. */
    local_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (local_socket < 0)
        msg_err_exit("socket");

    if (setsockopt(local_socket, SOL_SOCKET, SO_REUSEADDR, &enable_reuse, sizeof(enable_reuse)) < 0)
    {
        close(local_socket);
        msg_err_exit("setsockopt");
    }

    /* Lê e valida a porta de escuta do servidor. */
    printf("Porta local: ");
    if (scanf("%u", &input_port) != 1 || input_port > 65535)
    {
        close(local_socket);
        validation_err_exit("Porta invalida\n");
    }
    local_port = (unsigned short)input_port;

    /* Zera a estrutura para evitar lixo de memória em campos não usados. */
    memset(&local_address, 0, sizeof(local_address));

    /* Define IPv4 como família de endereços. */
    local_address.sin_family = AF_INET;

    /* Converte a porta para formato de rede (big-endian). */
    local_address.sin_port = htons(local_port);

    /*
     * Aceita conexões em qualquer interface local (INADDR_ANY),
     * útil para testes em loopback e também na rede local.
     */
    local_address.sin_addr.s_addr = htonl(INADDR_ANY);

    /* Associa o socket ao endereço/porta escolhidos. */
    if (bind(local_socket, (struct sockaddr *)&local_address, sizeof(local_address)) < 0)
    {
        close(local_socket);
        msg_err_exit("bind");
    }

    /* Coloca o socket em modo passivo para aguardar conexões de clientes. */
    if (listen(local_socket, BACKLOG_MAX) < 0)
    {
        close(local_socket);
        msg_err_exit("listen");
    }

    remote_address_length = sizeof(remote_address);

    printf("Aguardando conexao...\n");

    /*
     * Aceita a próxima conexão pendente.
     * A partir daqui, remote_socket representa a sessão com um cliente.
     */
    remote_socket = accept(local_socket, (struct sockaddr *)&remote_address, &remote_address_length);
    if (remote_socket < 0)
    {
        close(local_socket);
        msg_err_exit("accept");
    }

    if (inet_ntop(AF_INET, &remote_address.sin_addr, remote_ip, sizeof(remote_ip)) == NULL)
    {
        close(remote_socket);
        close(local_socket);
        msg_err_exit("inet_ntop");
    }

    printf("Conexao estabelecida com %s:%u\n", remote_ip, ntohs(remote_address.sin_port));
    printf("Aguardando mensagens...\n");
    do
    {
        /* Limpa o buffer para facilitar depuração e evitar resíduos visuais. */
        memset(message, 0, sizeof(message));

        /*
         * Recebe dados do cliente:
         * - valor negativo indica falha de rede
         * - 0 indica que o cliente encerrou a conexão
         */
        message_length = recv(remote_socket, message, BUFFER_SIZE - 1, 0);
        if (message_length < 0)
        {
            close(remote_socket);
            close(local_socket);
            msg_err_exit("recv");
        }
        if (message_length == 0)
            break;

        message[message_length] = '\0';

        /* Exibe no console o IP de origem e o conteúdo recebido. */
        printf("%s:%u -> %s\n", remote_ip, ntohs(remote_address.sin_port), message);
    } while (strcmp(message, EXIT_MESSAGE) != 0);

    /* Libera sockets ao encerrar o servidor. */
    printf("Encerrando\n");
    if (close(remote_socket) < 0)
    {
        close(local_socket);
        msg_err_exit("close");
    }
    if (close(local_socket) < 0)
        msg_err_exit("close");

    return 0;
}
