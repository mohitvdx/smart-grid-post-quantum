#ifndef CONTROL_CENTER_H
#define CONTROL_CENTER_H

#include "../fog_node/fog_node.h"
#include "../config.h"

typedef struct {
    int id;
    SmartMeterPacket all_packets_from_fogs[TOTAL_SMART_METERS];
    int total_packet_count;
    char bfv_public_key[MOCK_KEY_SIZE * 2];
    char bfv_private_key[MOCK_KEY_SIZE * 2]; // BFV keys are larger
    // All authentication and aggregation is BFV-based
} ControlCenter;

void initialize_control_center(ControlCenter* cc);
void receive_data_from_fog(ControlCenter* cc, FogNode* fog_nodes, int num_fog_nodes);
void sort_data_by_meter_id(ControlCenter* cc);
void decrypt_and_analyze_data(ControlCenter* cc);

#endif // CONTROL_CENTER_H