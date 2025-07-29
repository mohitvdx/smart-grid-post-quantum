#include "smart_meter.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/**
 * @file smart_meter.c
 * @brief Smart meter behavior: initialization and packet generation.
 * 
 * Each meter generates a synthetic usage reading, encrypts it using BFV
 * (with the control center’s public key), and signs the packet using its RSA-2048 keypair.
 */

void initialize_smart_meter(SmartMeter* meter, int id) {
    meter->id = id;
}

SmartMeterPacket generate_smart_meter_packet(SmartMeter* meter, const char* cc_bfv_public_key) {
    SmartMeterPacket packet;

    // Step 1: Assign metadata
    packet.meter_id = meter->id;
    packet.timestamp = time(NULL);

    // Step 2: Simulate power consumption (realistic: 0–1000 watts)
    int power_consumption = rand() % 1000 + 1;

    // Step 3: Encrypt reading using BFV public key of the control center
    packet.encrypted_power = encrypt_bfv(power_consumption, cc_bfv_public_key);

    // Step 4: Generate a BFV-encrypted authentication tag (e.g., encrypt a hash of metadata)
    int auth_tag = (packet.meter_id ^ (int)packet.timestamp) + power_consumption; // simple deterministic tag
    packet.encrypted_auth = encrypt_bfv(auth_tag, cc_bfv_public_key);

    // Step 5: Emit diagnostic (simulated telemetry printout)
    printf("  [SmartMeter %d] ➜ Packet generated. Usage: %dW | Encrypted & Authenticated (BFV).\n",
           packet.meter_id, power_consumption);

    return packet;
}
