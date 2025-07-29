#ifndef FOG_NODE_H
#define FOG_NODE_H

#include "../smart_meter/smart_meter.h"
#include "../config.h"

typedef struct {
    int id;
    SmartMeterPacket received_packets[NUM_SMART_METERS_PER_COLONY];
    int packet_count;
    BFVCiphertext* aggregated_auth;
} FogNode;

void initialize_fog_node(FogNode* node, int id);
void receive_and_verify_packets(FogNode* node, SmartMeterPacket* packets, int num_packets, const char* cc_bfv_private_key);
void generate_aggregated_auth(FogNode* node, const char* cc_bfv_public_key);

#endif // FOG_NODE_H

