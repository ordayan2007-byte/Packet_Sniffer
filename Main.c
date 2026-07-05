#include "Main.h"
#include "DataLink.h"



int main() 
{
    int sock_raw_fd = create_raw_socket();
    if (sock_raw_fd < 0) 
    {
        fprintf(stderr, "Failed to create raw socket\n");
    }

    unsigned char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    //while (1)
    for(int i = 0; i < 4; i++) 
    {
        int recv_len = recv_raw_packet(sock_raw_fd, buffer, BUFFER_SIZE);
        if(recv_len <= 0) 
        {
            fprintf(stderr, "Failed to receive raw packet\n");
            close(sock_raw_fd);
            return EXIT_FAILURE;
        }

        printf("#%d frame - len: %d\n", sock_count, recv_len);
        Ethernet_Parsing(buffer);

    }
    

    
    return 1;

}

/**
 * @brief Creates a raw socket for packet sniffing
 * @return The file descriptor of the created raw socket, or -1 on failure
 */
int create_raw_socket() 
{
    int sock_raw_fd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    return sock_raw_fd;
}

/**
 * @brief Receives a raw packet from the specified raw socket
 * @param sock_raw_fd The file descriptor of the raw socket
 * @param buffer The buffer to store the received packet
 * @param buffer_size The size of the buffer
 * @return the length of the recived data
 */
int recv_raw_packet(int sock_raw_fd, unsigned char *buffer, size_t buffer_size) 
{
    int recv_len = recv(sock_raw_fd, buffer, buffer_size, 0);
    if (recv_len < 0) 
    {
        perror("recv");
        return -1;
    }
    sock_count++;
    return recv_len;
}