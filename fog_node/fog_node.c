#include "fog_node.h"
#include <stdio.h>
#include <string.h>

/**
 * @file fog_node.c
 * @brief Fog node packet reception, signature verification, and aggregation logic.
 * 
 * Simulates a fog node acting as a trusted aggregator:
 *  - Verifies RSA signatures on incoming packets from meters.
 *  - Buffers valid packets locally.
 *  - Signs an aggregate proof over the entire batch.
 */

void initialize_fog_node(FogNode* node, int id) {
    node->id = id;
    node->packet_count = 0;
    node->aggregated_auth = NULL;
    memset(node->received_packets, 0, sizeof(node->received_packets));
}

void receive_and_verify_packets(FogNode* node, SmartMeterPacket* packets, int num_packets, const char* cc_bfv_private_key) {
    printf("    [FogNode %d] ➜ Receiving %d packets from colony meters.\n", node->id, num_packets);

    node->packet_count = 0;

    for (int i = 0; i < num_packets; ++i) {
        // Instead of signature verification, simulate BFV-based authentication check (e.g., decrypt and check tag)
        int expected_tag = (packets[i].meter_id ^ (int)packets[i].timestamp) + decrypt_bfv(packets[i].encrypted_power, cc_bfv_private_key);
        int decrypted_tag = decrypt_bfv(packets[i].encrypted_auth, cc_bfv_private_key);
        if (expected_tag == decrypted_tag) {
            printf("      ✓ Authenticated (BFV) for Meter %d\n", packets[i].meter_id);
            if (node->packet_count < NUM_SMART_METERS_PER_COLONY) {
                node->received_packets[node->packet_count++] = packets[i];
            } else {
                printf("      ⚠️ Packet buffer full — discarding excess packets\n");
                break;
            }
        } else {
            printf("      ✗ Authentication FAILED (BFV) for Meter %d\n", packets[i].meter_id);
        }
    }
}

void generate_aggregated_auth(FogNode* node, const char* cc_bfv_public_key) {
    // Create a simple deterministic tag for the batch (e.g., sum of meter IDs and timestamps)
    int batch_tag = 0;
    for (int i = 0; i < node->packet_count; ++i) {
        batch_tag += node->received_packets[i].meter_id ^ (int)node->received_packets[i].timestamp;
    }
    node->aggregated_auth = encrypt_bfv(batch_tag, cc_bfv_public_key);
    printf("    [FogNode %d] ➜ Aggregated %d packets; batch authenticated (BFV) and ready for Control Center.\n",
           node->id, node->packet_count);
}
