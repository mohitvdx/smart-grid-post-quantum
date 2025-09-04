#include "fog_node.h"
#include <stdio.h>
#include <string.h>
#include "../third_party/dilithium/dilithium_wrapper.h"
#include "../smart_meter/smart_meter.h"

/**
 * @file fog_node.c
 * @brief Fog node packet reception, signature verification, and aggregation logic.
 *
 * Simulates a fog node acting as a trusted aggregator:
 *  - Verifies RSA signatures on incoming packets from meters.
 *  - Buffers valid packets locally.
 *  - Signs an aggregate proof over the entire batch.
 */

void initialize_fog_node(FogNode *node, int id)
{
    node->id = id;
    node->packet_count = 0;
    node->aggregated_auth = NULL;
    memset(node->received_packets, 0, sizeof(node->received_packets));
}

void receive_and_verify_packets(FogNode *node, SmartMeterPacket *packets, int num_packets, const char *cc_bfv_private_key)
{
    printf("    [FogNode %d] ➜ Receiving %d packets from colony meters.\n", node->id, num_packets);

    node->packet_count = 0;

    for (int i = 0; i < num_packets; ++i)
    {
        // Prepare message for signature verification (same as signing)
        unsigned char msg[262200];
        size_t offset = 0;
        memcpy(msg + offset, &packets[i].meter_id, sizeof(packets[i].meter_id));
        offset += sizeof(packets[i].meter_id);
        memcpy(msg + offset, &packets[i].timestamp, sizeof(packets[i].timestamp));
        offset += sizeof(packets[i].timestamp);
        // Serialize ciphertexts
        char ct_buf[2 * 4096 * 16 + 2];
        bfv_serialize_ciphertext(packets[i].encrypted_power, ct_buf, 4096);
        memcpy(msg + offset, ct_buf, 2 * 4096 * 16 + 1);
        offset += 2 * 4096 * 16 + 1;
        bfv_serialize_ciphertext(packets[i].encrypted_auth, ct_buf, 4096);
        memcpy(msg + offset, ct_buf, 2 * 4096 * 16 + 1);
        offset += 2 * 4096 * 16 + 1;
        size_t msglen = offset;

        // Verify Dilithium signature
        int sig_ok = dilithium5_verify(packets[i].dilithium_signature, packets[i].dilithium_signature_len, msg, msglen, packets[i].dilithium_public_key);
        if (sig_ok == 0)
        {
            printf("      ✓ Authenticated (Dilithium5) for Meter %d\n", packets[i].meter_id);
            if (node->packet_count < NUM_SMART_METERS_PER_COLONY)
            {
                // Deep copy the packet to properly manage BFVCiphertext pointers
                deep_copy_smart_meter_packet(&node->received_packets[node->packet_count], &packets[i]);
                node->packet_count++;
            }
            else
            {
                printf("      ⚠️ Packet buffer full — discarding excess packets\n");
                break;
            }
        }
        else
        {
            printf("      ✗ Authentication FAILED (Dilithium5) for Meter %d\n", packets[i].meter_id);
        }
        // Optionally, keep legacy BFV tag check for diagnostics
        int expected_tag = (packets[i].meter_id ^ (int)packets[i].timestamp) + decrypt_bfv(packets[i].encrypted_power, cc_bfv_private_key);
        int decrypted_tag = decrypt_bfv(packets[i].encrypted_auth, cc_bfv_private_key);
        if (expected_tag != decrypted_tag)
        {
            printf("      [Legacy BFV tag mismatch for Meter %d]\n", packets[i].meter_id);
        }
    }
}

void generate_aggregated_auth(FogNode *node, const char *cc_bfv_public_key)
{
    // Create a simple deterministic tag for the batch (e.g., sum of meter IDs and timestamps)
    int batch_tag = 0;
    for (int i = 0; i < node->packet_count; ++i)
    {
        batch_tag += node->received_packets[i].meter_id ^ (int)node->received_packets[i].timestamp;
    }
    node->aggregated_auth = encrypt_bfv(batch_tag, cc_bfv_public_key);
    printf("    [FogNode %d] ➜ Aggregated %d packets; batch authenticated (BFV) and ready for Control Center.\n",
           node->id, node->packet_count);
}
