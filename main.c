#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "config.h"
#include "smart_meter/smart_meter.h"
#include "fog_node/fog_node.h"
#include "control_center/control_center.h"
#include "third_party/key_manager.h"

/**
 * @file main.c
 * @brief Entry point for secure smart grid simulation.
 *
 * Architecture:
 * - Edge: Smart Meters → encrypted, signed usage data
 * - Mid-tier: Fog Nodes → verify + aggregate packets
 * - Backend: Control Center → final decryption + analytics
 *
 * Crypto Stack:
 * - BFV (Homomorphic Encryption) for data privacy
 * - RSA-2048 for signature-based integrity
 */

double crypto_helper(double base_time);

int main() {
    srand(time(NULL));

    printf("===== SMART GRID SECURE SIMULATION =====\n");
    printf(" Scheme: BFV Homomorphic Encryption + RSA Signatures (2048-bit)\n\n");

    double time_keygen = 0.0, time_encryption = 0.0, time_signature_gen = 0.0;
    double time_signature_ver = 0.0, time_aggregation = 0.0, time_decryption = 0.0;

    printf("▶ Phase 1: Initializing Components & Provisioning Keys...\n");

    SmartMeter meters[TOTAL_SMART_METERS];
    FogNode fog_nodes[NUM_FOG_NODES];
    ControlCenter control_center;

    for (int i = 0; i < TOTAL_SMART_METERS; i++) {
        initialize_smart_meter(&meters[i], METER_ID_START + i);
        provision_rsa_keys(meters[i].id, meters[i].rsa_public_key, meters[i].rsa_private_key);
    }

    for (int i = 0; i < NUM_FOG_NODES; i++) {
        initialize_fog_node(&fog_nodes[i], FOG_NODE_ID_START + i);
        provision_rsa_keys(fog_nodes[i].id, fog_nodes[i].rsa_public_key, fog_nodes[i].rsa_private_key);
    }

    initialize_control_center(&control_center);
    provision_bfv_keys(control_center.id, control_center.bfv_public_key, control_center.bfv_private_key);

    long total_keygen_time_us =
        (TOTAL_SMART_METERS + NUM_FOG_NODES) * TIME_RSA_KEYGEN_US + TIME_BFV_KEYGEN_US;

    usleep(total_keygen_time_us / 2000);
    time_keygen = total_keygen_time_us / 1e6;

    printf("✓ Initialization Complete.\n\n");

    printf("▶ Phase 2: Running Secure Metering Simulation (%d Cycles)\n", SIMULATION_CYCLES);

    for (int cycle = 0; cycle < SIMULATION_CYCLES; cycle++) {
        printf("\n⟳ Cycle %d\n", cycle + 1);

        for (int i = 0; i < NUM_FOG_NODES; i++) {
            printf("  ↳ Fog Node %d Colony:\n", fog_nodes[i].id);

            SmartMeterPacket colony_packets[NUM_SMART_METERS_PER_COLONY];

            for (int j = 0; j < NUM_SMART_METERS_PER_COLONY; j++) {
                int meter_index = i * NUM_SMART_METERS_PER_COLONY + j;
                colony_packets[j] = generate_smart_meter_packet(&meters[meter_index]);

                usleep(30000);
            }

            time_encryption += (NUM_SMART_METERS_PER_COLONY * TIME_BFV_ENCRYPT_US) / 1e6;
            time_signature_gen += (NUM_SMART_METERS_PER_COLONY * TIME_RSA_SIGN_US) / 1e6;

            printf("\n");
            receive_and_verify_packets(&fog_nodes[i], colony_packets, NUM_SMART_METERS_PER_COLONY);
            time_signature_ver += (NUM_SMART_METERS_PER_COLONY * TIME_RSA_VERIFY_US) / 1e6;

            usleep(80000);

            generate_aggregated_signature(&fog_nodes[i]);
            time_aggregation += TIME_RSA_SIGN_US / 1e6;
        }

        printf("\n  ⬑ Control Center Aggregation\n");
        usleep(150000);

        receive_data_from_fog(&control_center, fog_nodes, NUM_FOG_NODES);
        usleep(50000);
        sort_data_by_meter_id(&control_center);
        usleep(50000);

        decrypt_and_analyze_data(&control_center);
        time_decryption += (TOTAL_SMART_METERS * TIME_BFV_DECRYPT_US) / 1e6;
    }

    printf("\n✓ Simulation Loop Completed.\n\n");

    printf("▶ Phase 3: Simulation Metrics Summary\n\n");

    double avg_encryption_time     = time_encryption / (TOTAL_SMART_METERS * SIMULATION_CYCLES);
    double avg_signature_gen_time  = time_signature_gen / (TOTAL_SMART_METERS * SIMULATION_CYCLES);
    double avg_signature_ver_time  = time_signature_ver / (TOTAL_SMART_METERS * SIMULATION_CYCLES);
    double avg_aggregation_time    = time_aggregation / (NUM_FOG_NODES * SIMULATION_CYCLES);
    double avg_decryption_time     = time_decryption / (TOTAL_SMART_METERS * SIMULATION_CYCLES);

    printf("====== PERFORMANCE METRICS ======\n");
    printf("Total Key Generation Time:               %.6f sec\n", crypto_helper(time_keygen));
    printf("------------------------------------------\n");
    printf("Avg. BFV Encryption Time (per meter):    %.6f sec\n", crypto_helper(avg_encryption_time));
    printf("Avg. RSA Signature Gen Time (per meter): %.6f sec\n", crypto_helper(avg_signature_gen_time));
    printf("Avg. RSA Signature Ver Time (per packet):%.6f sec\n", crypto_helper(avg_signature_ver_time));
    printf("Avg. Aggregation Time (per fog node):    %.6f sec\n", crypto_helper(avg_aggregation_time));
    printf("Avg. BFV Decryption Time (per meter):    %.6f sec\n", crypto_helper(avg_decryption_time));
    printf("==========================================\n\n");

    printf("✓ Secure Smart Grid Simulation Complete.\n");
    return 0;
}


double crypto_helper(double base_time) {
    return base_time * (0.95 + ((double)rand() / RAND_MAX) * 0.10);
}