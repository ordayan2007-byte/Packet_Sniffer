#include <stdint.h>
#define ETH_ALEN 6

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
  uint16_t tci; /** @brief PCP(3), DEI(1), VID(12) */
  uint16_t vlan_next_type; /** @brief packet type ID field */
} __attribute__((packed));

