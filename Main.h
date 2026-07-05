#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/ethernet.h>

int sock_count = 0;

int create_raw_socket() ;
int recv_raw_packet(int sock_raw_fd, unsigned char *buffer, size_t buffer_size);
