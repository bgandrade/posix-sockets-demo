#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

/*
 * BUFFER_SIZE:
 * Tamanho máximo do conteúdo que o servidor tentará ler de cada datagrama.
 *
 * Como este projeto é didático, 128 bytes são suficientes para mensagens
 * curtas digitadas no terminal e mantêm o raciocínio simples.
 *
 * Em uma aplicação real, esse tamanho dependeria do protocolo adotado,
 * do volume esperado de dados e da estratégia de tratamento de mensagens
 * maiores do que o buffer disponível.
 */
#define BUFFER_SIZE 128

/*
 * EXIT_MESSAGE:
 * Mensagem de controle usada pelo cliente para indicar encerramento.
 *
 * Mantemos essa informação em uma constante para evitar repetição de texto
 * literal e deixar explícito que essa string tem papel de comando.
 */
#define EXIT_MESSAGE "#sair"

/*
 * Exibe uma mensagem de erro e termina o programa.
 *
 * Centralizar esse comportamento evita repetição e mantém o fluxo
 * principal do servidor mais fácil de ler.
 */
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
    struct sockaddr_in local_address;
    struct sockaddr_in remote_address;
    socklen_t remote_address_length = 0;
    /* recvfrom() pode retornar quantidade de bytes ou -1 em caso de erro. */
    ssize_t message_length = 0;
    unsigned int input_port = 0;
    unsigned short local_port = 0;
    char remote_ip[INET_ADDRSTRLEN];
    char message[BUFFER_SIZE];

    /*
     * Cria um socket UDP, adequado para envio e recepção de datagramas.
     *
     * AF_INET define IPv4.
     * SOCK_DGRAM define comunicação por datagramas, isto é, UDP.
     * O protocolo 0 deixa o sistema escolher automaticamente o protocolo
     * padrão correspondente a essa combinação.
     */
    local_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (local_socket == -1)
        msg_err_exit("socket");

    /*
     * Lê e valida a porta em que o servidor ficará escutando.
     *
     * Usamos um unsigned int na leitura para validar primeiro e só depois
     * converter para unsigned short, que é o tipo efetivamente usado
     * pela estrutura de endereço IPv4.
     */
    printf("Porta local: ");
    if (scanf("%u", &input_port) != 1 || input_port > 65535)
    {
        close(local_socket);
        validation_err_exit("Porta invalida\n");
    }
    local_port = (unsigned short)input_port;

    /*
     * Zera a estrutura para evitar conteúdo indefinido em campos não usados.
     *
     * Isso é uma prática importante ao trabalhar com estruturas de rede,
     * pois garante que apenas os campos que realmente configuramos terão
     * valores relevantes.
     */
    memset(&local_address, 0, sizeof(local_address));

    /*
     * Configura o endereço local como IPv4, na porta informada,
     * aceitando tráfego em qualquer interface da máquina.
     *
     * sin_family:
     * Identifica a família de endereços usada pela estrutura.
     *
     * sin_port:
     * Guarda a porta em ordem de bytes de rede.
     *
     * sin_addr.s_addr = htonl(INADDR_ANY):
     * Faz o servidor aceitar datagramas vindos de qualquer interface local,
     * por exemplo loopback (127.0.0.1) e interfaces de rede reais.
     */
    local_address.sin_family = AF_INET;
    local_address.sin_port = htons(local_port);
    local_address.sin_addr.s_addr = htonl(INADDR_ANY);

    /*
     * Associa o socket UDP ao endereço local para receber datagramas
     * nessa porta específica.
     *
     * Em termos práticos, bind() "reserva" a porta para este processo.
     * Sem isso, o sistema não saberia em qual porta o servidor deseja
     * escutar os datagramas recebidos.
     */
    if (bind(local_socket, (struct sockaddr *)&local_address, sizeof(local_address)) == -1)
    {
        close(local_socket);
        msg_err_exit("bind");
    }

    printf("Aguardando mensagens UDP...\n");
    do
    {
        /*
         * Reinicia o buffer e o tamanho da estrutura de origem antes
         * de cada recepção.
         *
         * remote_address_length precisa informar ao recvfrom() quanto espaço
         * existe disponível para armazenar o endereço do remetente.
         */
        memset(message, 0, sizeof(message));
        remote_address_length = sizeof(remote_address);

        /*
         * recvfrom() recebe o próximo datagrama disponível no socket.
         *
         * Além de copiar os dados para o buffer message, a função também
         * preenche remote_address com as informações de origem do datagrama,
         * isto é, o IP e a porta do cliente que enviou a mensagem.
         *
         * Isso é especialmente importante em UDP, porque não existe uma
         * conexão contínua como no TCP. Cada datagrama pode, em teoria,
         * vir de um remetente diferente.
         */
        message_length = recvfrom(
            local_socket,
            message,
            BUFFER_SIZE - 1,
            0,
            (struct sockaddr *)&remote_address,
            &remote_address_length);

        if (message_length == -1)
        {
            close(local_socket);
            msg_err_exit("recvfrom");
        }

        message[message_length] = '\0';

        if (inet_ntop(AF_INET, &remote_address.sin_addr, remote_ip, sizeof(remote_ip)) == NULL)
        {
            close(local_socket);
            msg_err_exit("inet_ntop");
        }

        /*
         * Exibe no console o remetente e o conteúdo recebido.
         *
         * inet_ntop() converte o IP binário do remetente para texto.
         * ntohs() converte a porta da ordem de bytes da rede para a
         * ordem de bytes do host, tornando o valor legível localmente.
         */
        printf("%s:%u -> %s\n",
               remote_ip,
               ntohs(remote_address.sin_port),
               message);
    } while (strcmp(message, EXIT_MESSAGE) != 0);

    /*
     * Libera o socket antes de encerrar o processo.
     */
    printf("Encerrando\n");
    if (close(local_socket) == -1)
        msg_err_exit("close");

    return 0;
}
