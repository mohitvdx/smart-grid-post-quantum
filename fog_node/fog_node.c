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
    memset(node->rsa_public_key, 0, MOCK_KEY_SIZE);
    memset(node->rsa_private_key, 0, MOCK_KEY_SIZE);
    memset(node->received_packets, 0, sizeof(node->received_packets));
}

void receive_and_verify_packets(FogNode* node, SmartMeterPacket* packets, int num_packets) {
    printf("    [FogNode %d] ➜ Receiving %d packets from colony meters.\n", node->id, num_packets);

    node->packet_count = 0;

    for (int i = 0; i < num_packets; ++i) {
        // Reconstruct signed data string for verification
        char data_to_verify[256];
        snprintf(data_to_verify, sizeof(data_to_verify), "%d%ld", packets[i].meter_id, packets[i].timestamp);

        // VERIFY SIGNATURE — placeholder key (simulate real per-meter public key retrieval)
        if (verify_signature(data_to_verify, packets[i].signature, "METER_RSA_PUBLIC_KEY")) {
            printf("      ✓ Signature verified for Meter %d\n", packets[i].meter_id);

            if (node->packet_count < NUM_SMART_METERS_PER_COLONY) {
                node->received_packets[node->packet_count++] = packets[i];
            } else {
                printf("      ⚠️ Packet buffer full — discarding excess packets\n");
                break;
            }
        } else {
            printf("      ✗ Signature verification FAILED for Meter %d\n", packets[i].meter_id);
        }
    }
}

void generate_aggregated_signature(FogNode* node) {
    // Create a summary string to represent aggregated data
    char data_to_sign[1024];
    snprintf(data_to_sign, sizeof(data_to_sign), "fog_node_%d_aggregated_data_for_%d_packets",
             node->id, node->packet_count);

    // Generate aggregated signature using fog node's private key
    node->aggregated_signature = generate_signature(data_to_sign, node->rsa_private_key);

    printf("    [FogNode %d] ➜ Aggregated %d packets; batch signed and ready for Control Center.\n",
           node->id, node->packet_count);
}
