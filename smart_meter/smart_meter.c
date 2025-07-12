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

    // Clear key buffers (safety in uninitialized use)
    memset(meter->rsa_public_key, 0, MOCK_KEY_SIZE);
    memset(meter->rsa_private_key, 0, MOCK_KEY_SIZE);
}

SmartMeterPacket generate_smart_meter_packet(SmartMeter* meter) {
    SmartMeterPacket packet;

    // Step 1: Assign metadata
    packet.meter_id = meter->id;
    packet.timestamp = time(NULL);

    // Step 2: Simulate power consumption (realistic: 0–1000 watts)
    int power_consumption = rand() % 1000 + 1;

    // Step 3: Encrypt reading using BFV public key of the control center
    // Note: In real systems, the public key would be securely fetched from a PKI or pre-provisioned
    packet.encrypted_power = encrypt_bfv(power_consumption, "CONTROL_CENTER_BFV_PUBLIC_KEY");

    // Step 4: Prepare and sign packet metadata
    char data_to_sign[256];
    snprintf(data_to_sign, sizeof(data_to_sign), "%d%ld", packet.meter_id, packet.timestamp);

    packet.signature = generate_signature(data_to_sign, meter->rsa_private_key);

    // Step 5: Emit diagnostic (simulated telemetry printout)
    printf("  [SmartMeter %d] ➜ Packet generated. Usage: %dW | Encrypted & Signed.\n",
           packet.meter_id, power_consumption);

    return packet;
}
