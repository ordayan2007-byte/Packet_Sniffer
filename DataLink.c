#include "DataLink.h"
#include "Network.h"

/**
 * @brief recives a buffer and prints the arguments of the dataLink layer
 * @param buffer 
 */
int Ethernet_Parsing(unsigned char * buffer)
{
    struct ether_header* ethernet = (struct ether_header*) buffer;
    unsigned short etherType = ntohs(ethernet->ether_type);
    uint8_t vlan_len = 0;

    printf("---Layer 2---\n");
    printf("Protocol: Ethernet II\n");

    printf("dest MAC is: ");
    print_MAC(ethernet->ether_dhost);

    printf("src MAC is: ");
    print_MAC(ethernet->ether_shost);

    if (etherType == 0x8100)
    {
        struct vlan_header* vlan = (struct vlan_header*) (buffer + 12);
        printf("tpid: 0x8100 (vlan)");
        printf("PCP: %d\n", (vlan->tci>>13) & 0x07);
        printf("dei: %d\n", (vlan->tci>>12) & 0x01);
        printf("vid: %d\n", vlan->tci & 0x0FFF);
        etherType = ntohs(vlan->vlan_next_type);
        vlan_len = 4;
    }

    switch (etherType)
    {
    case 0x0800:
        IPv4_parsing(buffer + 14 + vlan_len);
        break;
    case 0x0806:
        ARP_parsing(buffer + 14 + vlan_len);
        break;
    default:
        printf("unknown protocol (%04X)\n\n", ethernet->ether_type);
        break;
    }
    
    return 1;
}

void print_MAC(uint8_t MAC[])
{
    printf("%02X:%02X:%02X:%02X:%02X:%02X\n",MAC[0],MAC[1],MAC[2],MAC[3],MAC[4],MAC[5]);
}

void print_IP(uint8_t IP[])
{
    printf("%d.%d.%d.%d", IP[0], IP[1], IP[2], IP[3]);
}


int ARP_parsing(unsigned char * buffer)
{
    struct ARP_header * header = (struct ARP_header *)buffer;

    printf("current protocol: ARP");
    
    printf("hardware type: %04X\n", ntohs(header->hardware_type));

    printf("protocol type: %04X\n", ntohs(header->protocol_type));

    printf("hardware size: %d\n", header->hardware_size);

    printf("protocol size: %d\n", header->protocol_size);

    printf("Opcode: %04X\n", ntohs(header->Opcode));

    printf("sender MAC: ");
    print_MAC(header->sender_MAC);

    printf("sender IP: ");
    print_IP(header->sender_IP);

    printf("target MAC: ");
    print_MAC(header->target_MAC);

    printf("target IP: ");
    print_IP(header->target_IP);
    return 1;

}

