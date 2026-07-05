#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/ethernet.h>

#define BUFFER_SIZE 65536
#define ETH_MAC_ALEN 6
#define ARP_MAC_ALEN 6

/**
 * @brief ethernet header basic struct without vlan
 */
struct ether_header
{
  uint8_t ether_dhost[ETH_ALEN];	/* destination eth addr	*/
  uint8_t ether_shost[ETH_ALEN];	/* source ether addr	*/
  uint16_t ether_type;		        /* packet type ID field	*/
} __attribute__ ((__packed__));

/**
 * @brief vlan header struct 
 * @brief PCP(3) - priority code point - quality of service priority
 * @brief DEI(1) - flag for packet dropping during congestion
 * @brief VID(12) - vlan ID field
 */
struct vlan_header
{
  uint16_t vlan_tpid;
  uint16_t tci; /** PCP(3), DEI(1), VID(12) */
  uint16_t vlan_next_type; /** packet type ID field */
} __attribute__((packed));

struct ARP_header
{
  uint16_t hardware_type;
  uint16_t protocol_type;
  uint8_t hardware_size;
  uint8_t protocol_size;
  uint16_t Opcode;
  uint8_t Sender_MAC[];
}


int Ethernet_Parsing(unsigned char* buffer);
int print_MAC(uint8_t MAC[]);
