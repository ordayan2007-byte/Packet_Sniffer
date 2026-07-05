#include "Network.h"
#include "DataLink.h"


int IPv4_parsing(unsigned char * buffer)
{
    struct IPv4_header * header = (struct IPv4_header *)buffer;

    printf("---Layer 3---\n");

    printf("current protocol: IPv4\n");

    printf("version: %d\n", header->version_and_IHL >> 4);

    uint8_t IHL = header->version_and_IHL & 0x0F;
    printf("IHL: %d\n", IHL);

    printf("TOS: %d\n", header->TOS);

    printf("Total Length: %d\n", header->total_len);

    printf("Identification: %d\n", header->ID);

    uint8_t DF = (ntohs(header->flags_and_frag_offset) >> 14) & 1;
    uint8_t MF = (ntohs(header->flags_and_frag_offset) >> 15) & 1;
    printf("Dont Fragment: %d\n", DF);
    printf("More Fragments: %d\n", MF);

    unsigned short FO = ntohs(header->flags_and_frag_offset) & 0x1FFF;
    printf("Fragment Offset: %d\n", FO);

    printf("TTL: %d\n", header->TTL);

    uint8_t protocol = header->protocol;
    printf("protocol: %04x\n", protocol);

    printf("checksum: %d\n", header->checksum);

    print_IP(header->src_IP);

    printf("src IP: ");
    print_IP(header->src_IP);

    printf("dest IP: ");
    print_IP(header->dest_IP);

    if (IHL > 5)
    {
        printf("options len: %d\n\n", (IHL * 4) - 20);
    }
    else
    {
        printf("no additional options\n\n");
    }

    switch (protocol)
    {
    case 0x01: /**ICMP protocol */
        ICMP_parsing(buffer + (IHL * 4));
        break;

    case 0x06: /**TCP protocol */
        
        break;

    case 0x11: /**UDP protocol */

        break;
    
    default:
        break;
    }

    return 1;
}

int ICMP_parsing(unsigned char * buffer)
{
    struct ICMP_header * header = (struct ICMP_header *)buffer;

    printf("current protocol: ICMP");

    printf("type: %d\n", header->type);

    printf("code: %d\n", header->code);

    printf("checksum: %d\n", header->checksum);

    printf("rest of header: %d\n", header->rest_of_header);

    return 1;
}

