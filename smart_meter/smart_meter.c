#include "smart_meter.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "../third_party/dilithium/dilithium_wrapper.h"

/**
 * @file smart_meter.c
 * @brief Smart meter behavior: initialization and packet generation.
 *
 * Each meter generates a synthetic usage reading, encrypts it using BFV
 * (with the control center’s public key), 
 */

void initialize_smart_meter(SmartMeter *meter, int id)
{
    meter->id = id;
    // Generate persistent Dilithium keypair for this meter
    dilithium5_keypair(meter->dilithium_public_key, meter->dilithium_private_key);
}

SmartMeterPacket generate_smart_meter_packet(SmartMeter *meter, const char *cc_bfv_public_key)
{
    SmartMeterPacket packet;

    // Step 1: Assign metadata
    packet.meter_id = meter->id;
    packet.timestamp = time(NULL);

    // Step 2: Simulate power consumption (realistic: 0–1000 watts)
    int power_consumption = rand() % 1000 + 1;

    // Step 3: Encrypt reading using BFV public key of the control center
    packet.encrypted_power = encrypt_bfv(power_consumption, cc_bfv_public_key);

    // Step 4: Generate a BFV-encrypted authentication tag (legacy/optional)
    int auth_tag = (packet.meter_id ^ (int)packet.timestamp) + power_consumption;
    packet.encrypted_auth = encrypt_bfv(auth_tag, cc_bfv_public_key);

    // Step 5: Use persistent Dilithium keypair (post-quantum signature)
    memcpy(packet.dilithium_public_key, meter->dilithium_public_key, DILITHIUM5_PUBLIC_KEY_BYTES);

    // Step 6: Serialize data to sign (meter_id, timestamp, encrypted_power, encrypted_auth)
    unsigned char msg[262200]; // Buffer for message (large enough for two ciphertexts)
    size_t offset = 0;
    memcpy(msg + offset, &packet.meter_id, sizeof(packet.meter_id));
    offset += sizeof(packet.meter_id);
    memcpy(msg + offset, &packet.timestamp, sizeof(packet.timestamp));
    offset += sizeof(packet.timestamp);
    // Serialize ciphertexts
    char ct_buf[2 * 4096 * 16 + 2];
    bfv_serialize_ciphertext(packet.encrypted_power, ct_buf, 4096);
    memcpy(msg + offset, ct_buf, 2 * 4096 * 16 + 1);
    offset += 2 * 4096 * 16 + 1;
    bfv_serialize_ciphertext(packet.encrypted_auth, ct_buf, 4096);
    memcpy(msg + offset, ct_buf, 2 * 4096 * 16 + 1);
    offset += 2 * 4096 * 16 + 1;
    size_t msglen = offset;

    // Step 7: Sign the message
    size_t siglen = 0;
    dilithium5_sign(packet.dilithium_signature, &siglen, msg, msglen, meter->dilithium_private_key);
    packet.dilithium_signature_len = siglen; // Buffer is already DILITHIUM5_SIGNATURE_BYTES

    // Step 8: Emit diagnostic
    printf("  [SmartMeter %d] ➜ Packet generated. Usage: %dW | Encrypted & Authenticated (Dilithium5).\n",
           packet.meter_id, power_consumption);
    return packet;
}

void deep_copy_smart_meter_packet(SmartMeterPacket *dest, const SmartMeterPacket *src)
{
    if (!dest || !src)
    {
        printf("[deep_copy_smart_meter_packet] Null pointer: dest=%p, src=%p\n", (void *)dest, (void *)src);
        return;
    }
    dest->meter_id = src->meter_id;
    dest->timestamp = src->timestamp;
    dest->encrypted_power = src->encrypted_power ? bfv_deepcopy_ciphertext(src->encrypted_power) : NULL;
    dest->encrypted_auth = src->encrypted_auth ? bfv_deepcopy_ciphertext(src->encrypted_auth) : NULL;
    memcpy(dest->dilithium_signature, src->dilithium_signature, DILITHIUM5_SIGNATURE_BYTES);
    dest->dilithium_signature_len = src->dilithium_signature_len;
    memcpy(dest->dilithium_public_key, src->dilithium_public_key, DILITHIUM5_PUBLIC_KEY_BYTES);
    printf("[deep_copy_smart_meter_packet] src->encrypted_power=%p, src->encrypted_auth=%p | dest->encrypted_power=%p, dest->encrypted_auth=%p\n", (void *)src->encrypted_power, (void *)src->encrypted_auth, (void *)dest->encrypted_power, (void *)dest->encrypted_auth);
}
