#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/ethernet.h>

#define BUFFER_SIZE 65536
//#define PROT_NAMES[] {{0x0800, "IPv4"}, {0x8100, "VLAN"}, {0x0806, "ARP"}}

int Ethernet_Parsing(unsigned char* buffer);
