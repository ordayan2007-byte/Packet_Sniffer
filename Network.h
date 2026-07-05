#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/ethernet.h>

#define IPv4_IP_ALEN 4

struct IPv4_header {

    uint8_t version_and_IHL;
    uint8_t TOS;
    uint16_t total_len;
    uint16_t ID;
    uint16_t flags_and_frag_offset;
    uint8_t TTL;
    uint8_t protocol;
    uint16_t checksum;
    uint8_t src_IP[IPv4_IP_ALEN];
    uint8_t dest_IP[IPv4_IP_ALEN];
} __attribute__((packed));

struct ICMP_header {

    uint8_t type; /**defines the general meaning of the ICMP massege */
    uint8_t code; /**gives specific details about the type */
    uint16_t checksum; /**indicates if the data is coruppted or not  */
    uint32_t rest_of_header;
} __attribute__((packed));



int IPv4_parsing(unsigned char * buffer);