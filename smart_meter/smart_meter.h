#ifndef SMART_METER_H
#define SMART_METER_H

/**
 * @file smart_meter.h
 * @brief Data structures and interface for smart meter simulation node.
 * 
 * Each smart meter:
 *   - Collects power usage readings.
 *   - Encrypts data using BFV (with control center's public key).
 *   - Signs payload using its own RSA-2048 private key.
 * 
 * Meters do not perform decryption or homomorphic ops — they operate in constrained edge roles.
 */

#include "../config.h"
#include "../crypto/crypto_utils.h"

// --------------------------------------------------
// Smart Meter → Fog Packet Format
// --------------------------------------------------

typedef struct {
    int meter_id;                 ///< ID of the originating smart meter
    long timestamp;               ///< UNIX epoch time of reading
    BFVCiphertext encrypted_power;///< Power usage reading, encrypted under BFV
    RsaSignature signature;       ///< RSA signature of the reading
} SmartMeterPacket;

// --------------------------------------------------
// Smart Meter Device Definition
// --------------------------------------------------

typedef struct {
    int id;                                   ///< Meter device ID
    char rsa_public_key[MOCK_KEY_SIZE];       ///< Device's RSA public key
    char rsa_private_key[MOCK_KEY_SIZE];      ///< Device's RSA private key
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
void initialize_smart_meter(SmartMeter* meter, int id);

/**
 * @brief Generate a signed and encrypted packet from a smart meter.
 * @param meter Pointer to initialized SmartMeter.
 * @return A SmartMeterPacket containing encrypted data + signature.
 */
SmartMeterPacket generate_smart_meter_packet(SmartMeter* meter);

#endif // SMART_METER_H
