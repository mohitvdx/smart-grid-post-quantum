#ifndef SMART_METER_H
#define SMART_METER_H

/**
 * @file smart_meter.h
 * @brief Data structures and interface for smart meter simulation node.
 *
 * Each smart meter:
 *   - Collects power usage readings.
 *   - Encrypts data using BFV (with control center's public key).
 *
 * Meters do not perform decryption or homomorphic ops — they operate in constrained edge roles.
 */

#include "../config.h"
#include "../crypto/crypto_utils.h"
#include "../third_party/dilithium/dilithium_wrapper.h"

// --------------------------------------------------
// Smart Meter → Fog Packet Format
// --------------------------------------------------

typedef struct
{
    int meter_id;                                                    ///< ID of the originating smart meter
    long timestamp;                                                  ///< UNIX epoch time of reading
    BFVCiphertext *encrypted_power;                                  ///< Power usage reading, encrypted under BFV
    BFVCiphertext *encrypted_auth;                                   ///< BFV-based authentication tag (legacy/optional)
    unsigned char dilithium_signature[DILITHIUM5_SIGNATURE_BYTES];   ///< Dilithium5 signature over packet
    size_t dilithium_signature_len;                                  ///< Actual Dilithium5 signature length
    unsigned char dilithium_public_key[DILITHIUM5_PUBLIC_KEY_BYTES]; ///< Smart meter's Dilithium5 public key
} SmartMeterPacket;

void deep_copy_smart_meter_packet(SmartMeterPacket *dest, const SmartMeterPacket *src);

// --------------------------------------------------
// Smart Meter Device Definition
// --------------------------------------------------

typedef struct
{
    int id; ///< Meter device ID
    unsigned char dilithium_public_key[DILITHIUM5_PUBLIC_KEY_BYTES];
    unsigned char dilithium_private_key[DILITHIUM5_SECRET_KEY_BYTES];
    // Note: Meters do not generate or store BFV keys — they only encrypt using public BFV key from Control Center
} SmartMeter;

// --------------------------------------------------
// API Functions
// --------------------------------------------------

/**
 * @brief Initialize a smart meter instance.
 * @param meter Pointer to SmartMeter object.
 * @param id    Unique device identifier.
 */
void initialize_smart_meter(SmartMeter *meter, int id);

/**
 * @brief Generate a signed and encrypted packet from a smart meter.
 * @param meter Pointer to initialized SmartMeter.
 * @return A SmartMeterPacket containing encrypted data + signature.
 */
SmartMeterPacket generate_smart_meter_packet(SmartMeter *meter, const char *cc_bfv_public_key);

#endif // SMART_METER_H
