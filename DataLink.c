#include "DataLink.h"
#include "protStructsL2.h"

/**
 * @brief recives a buffer and prints the arguments of the dataLink layer
 * @param buffer 
 */
int Ethernet_Parsing(unsigned char * buffer)
{
    struct ether_header* ethernet = (struct ether_header*) buffer;
    unsigned short etherType = ntohs(ethernet->ether_type);

    printf("Layer 2\n");
    printf("Protocol: Ethernet II\n");
    printf("dest MAC is: %02X:%02X:%02X:%02X:%02X:%02X\n",
       (unsigned int)ethernet->ether_dhost[0],
       (unsigned int)ethernet->ether_dhost[1],
       (unsigned int)ethernet->ether_dhost[2],
       (unsigned int)ethernet->ether_dhost[3],
       (unsigned int)ethernet->ether_dhost[4],
       (unsigned int)ethernet->ether_dhost[5]);

    printf("src MAC is: %02X:%02X:%02X:%02X:%02X:%02X\n",
       (unsigned int)ethernet->ether_shost[0],
       (unsigned int)ethernet->ether_shost[1],
       (unsigned int)ethernet->ether_shost[2],
       (unsigned int)ethernet->ether_shost[3],
       (unsigned int)ethernet->ether_shost[4],
       (unsigned int)ethernet->ether_shost[5]);


    if (etherType == 0x8100)
    {
        struct vlan_header* vlan = (struct vlan_header*) (buffer+12);
        printf("tpid: 0x8100 (vlan)");
        printf("PCP: %d\n", (vlan->tci>>13) & 0x07);
        printf("dei: %d\n", (vlan->tci>>12) & 0x01);
        printf("vid: %d\n", vlan->tci & 0x0FFF);
        etherType = ntohs(vlan->vlan_next_type);
    }

    char * protocol_name;
    switch (etherType)
    {
    case 0x0800:
        protocol_name = "IPv4";
        break;
    case 0x0806:
        protocol_name = "ARP";
        break;
    default:
        protocol_name = "unknown protocol";
        break;
    }
    
    printf ("etherType: %04X - %s\n\n", etherType, protocol_name);
    
    return 1;

}