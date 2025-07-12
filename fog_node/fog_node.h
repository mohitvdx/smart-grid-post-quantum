#ifndef FOG_NODE_H
#define FOG_NODE_H

/**
 * @file fog_node.h
 * @brief Mid-tier aggregation layer in secure smart grid architecture.
 * 
 * Fog nodes serve as semi-trusted intermediaries:
 *   - Receive encrypted + signed packets from smart meters.
 *   - Verify individual RSA signatures.
 *   - Temporarily store data and compute an aggregate digital signature.
 *   - Forward verified data to the control center.
 * 
 * This emulates fog computing principles: low-latency edge processing before cloud uplink.
 */

#include "../smart_meter/smart_meter.h"
#include "../config.h"

// --------------------------------------------------
// Fog Node Definition
// --------------------------------------------------

typedef struct {
    int id;                                          ///< Fog node ID
    SmartMeterPacket received_packets[NUM_SMART_METERS_PER_COLONY]; ///< Buffer of incoming packets
    int packet_count;                                ///< Count of verified packets received
    RsaSignature aggregated_signature;               ///< RSA signature on entire verified batch
    char rsa_public_key[MOCK_KEY_SIZE];              ///< Fog's RSA public key
    char rsa_private_key[MOCK_KEY_SIZE];             ///< Fog's RSA private key
} FogNode;

// --------------------------------------------------
// API Functions
// --------------------------------------------------

/**
 * @brief Initialize a fog node with identity and empty buffers.
 * @param node Pointer to FogNode object.
 * @param id   Unique fog node identifier.
 */
void initialize_fog_node(FogNode* node, int id);

/**
 * @brief Accept and verify a batch of packets from associated smart meters.
 * 
 * Verifies each individual RSA signature and stores valid packets only.
 * 
 * @param node       Pointer to the receiving fog node.
 * @param packets    Array of SmartMeterPacket received from colony.
 * @param num_packets Number of packets in the batch.
 */
void receive_and_verify_packets(FogNode* node, SmartMeterPacket* packets, int num_packets);

/**
 * @brief Generate a single RSA signature covering all verified packets.
 * 
 * This serves as a compact authentication proof from the fog node to the control center.
 * Typically signed over a hash tree root or packet summary.
 * 
 * @param node Pointer to FogNode.
 */
void generate_aggregated_signature(FogNode* node);

#endif // FOG_NODE_H
