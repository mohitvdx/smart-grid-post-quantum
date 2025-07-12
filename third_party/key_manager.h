#ifndef KEY_MANAGER_H
#define KEY_MANAGER_H

/**
 * @file key_manager.h
 * @brief Key provisioning interface for cryptographic components.
 * 
 * This module provides entity-specific RSA and BFV key provisioning
 * for simulation participants: smart meters, fog nodes, and control center.
 * 
 * Each function populates the simulated public/private keypair
 * as hex-encoded strings using deterministic mock logic.
 */

#include "../config.h"

/**
 * @brief Provision RSA-2048 keypair for a given entity.
 * @param entity_id        Unique ID of the entity (meter/fog node).
 * @param public_key_out   Output buffer for simulated public key (hex).
 * @param private_key_out  Output buffer for simulated private key (hex).
 */
void provision_rsa_keys(int entity_id, char* public_key_out, char* private_key_out);

/**
 * @brief Provision BFV homomorphic keypair for control center.
 * @param entity_id        Unique ID of the control center.
 * @param public_key_out   Output buffer for simulated BFV public key (hex).
 * @param private_key_out  Output buffer for simulated BFV secret key (hex).
 */
void provision_bfv_keys(int entity_id, char* public_key_out, char* private_key_out);

#endif // KEY_MANAGER_H
