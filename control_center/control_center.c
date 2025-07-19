#include "control_center.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initialize_control_center(ControlCenter* cc) {
    cc->id = CONTROL_CENTER_ID;
    cc->total_packet_count = 0;
    memset(cc->bfv_public_key, 0, sizeof(cc->bfv_public_key));
    memset(cc->bfv_private_key, 0, sizeof(cc->bfv_private_key));
}

void receive_data_from_fog(ControlCenter* cc, FogNode* fog_nodes, int num_fog_nodes) {
    printf("      [ControlCenter] -> Receiving aggregated data from Fog Node network.\n");
    cc->total_packet_count = 0;
    for (int i = 0; i < num_fog_nodes; i++) {
        printf("        - Processing data from FogNode %d...\n", fog_nodes[i].id);
        // Optionally: Verify fog node's batch authentication (BFV-based)
        if (fog_nodes[i].aggregated_auth) {
            int batch_tag = 0;
            for (int k = 0; k < fog_nodes[i].packet_count; ++k) {
                batch_tag += fog_nodes[i].received_packets[k].meter_id ^ (int)fog_nodes[i].received_packets[k].timestamp;
            }
            int decrypted_batch_tag = decrypt_bfv(fog_nodes[i].aggregated_auth, cc->bfv_private_key);
            if (batch_tag == decrypted_batch_tag) {
                printf("          ✓ FogNode %d batch authenticated (BFV).\n", fog_nodes[i].id);
            } else {
                printf("          ✗ FogNode %d batch authentication FAILED (BFV).\n", fog_nodes[i].id);
            }
        }
        for (int j = 0; j < fog_nodes[i].packet_count; j++) {
            if (cc->total_packet_count < TOTAL_SMART_METERS) {
                cc->all_packets_from_fogs[cc->total_packet_count++] = fog_nodes[i].received_packets[j];
            }
        }
    }
}

int compare_packets(const void* a, const void* b) {
    SmartMeterPacket* packetA = (SmartMeterPacket*)a;
    SmartMeterPacket* packetB = (SmartMeterPacket*)b;
    return (packetA->meter_id - packetB->meter_id);
}

void sort_data_by_meter_id(ControlCenter* cc) {
    qsort(cc->all_packets_from_fogs, cc->total_packet_count, sizeof(SmartMeterPacket), compare_packets);
    printf("      [ControlCenter] -> Sorted all %d received packets by Meter ID.\n", cc->total_packet_count);
}

void decrypt_and_analyze_data(ControlCenter* cc) {
    printf("      [ControlCenter] -> Decrypting data with BFV private key for analysis...\n");
    for (int i = 0; i < cc->total_packet_count; i++) {
        int power = decrypt_bfv(cc->all_packets_from_fogs[i].encrypted_power, cc->bfv_private_key);
    }
    printf("      [ControlCenter] -> Decryption and analysis complete.\n");
}