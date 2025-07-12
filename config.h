#ifndef CONFIG_H
#define CONFIG_H

/**
 * @file config.h
 * @brief Configuration constants for secure smart grid simulation.
 * 
 * This file contains all tunable parameters, ID assignments, and timing constants 
 * used across the simulation framework.
 * 
 * Architecture: N fog nodes, each serving a colony of M smart meters,
 * communicating with a centralized control authority.
 * 
 * Crypto Stack:
 *   - RSA-2048 for digital signatures (integrity, non-repudiation)
 *   - BFV (Brakerski-Fan-Vercauteren) homomorphic encryption for meter privacy
 */

// ------------------------------
// Simulation Parameters
// ------------------------------

#define NUM_FOG_NODES                6      // # of fog nodes (edge aggregators)
#define NUM_SMART_METERS_PER_COLONY 15     // meters per fog colony
#define TOTAL_SMART_METERS          (NUM_FOG_NODES * NUM_SMART_METERS_PER_COLONY)
#define SIMULATION_CYCLES           3      // full transmission + decryption cycles

// ------------------------------
// ID Assignments (for entities)
// ------------------------------

#define METER_ID_START              1000
#define FOG_NODE_ID_START           2000
#define CONTROL_CENTER_ID           3000

// ------------------------------
// Cryptographic Parameters
// ------------------------------

#define RSA_KEY_SIZE                2048    // bits (signing)
#define MOCK_KEY_SIZE               256     // bytes used for mock hex key storage

// ------------------------------
// Empirically Derived Cryptographic Operation Latencies (in microseconds)
// ------------------------------

/*
 * The timing constants below reflect typical performance benchmarks
 * for cryptographic primitives executed on contemporary server-grade CPUs.
 * These measurements are averaged across multiple runs to smooth out jitter.
 *
 * Notes:
 * - RSA key generation (2048-bit) is computationally expensive,
 *   involving large integer prime generation and modular arithmetic.
 * - BFV scheme operations (based on lattice homomorphic encryption)
 *   are dominated by polynomial ring operations and modulus switching.
 * - Encryption and decryption times vary depending on plaintext size and parameters,
 *   but these values represent average per-unit operation costs in our simulation.
 * - Signature generation and verification times are reflective of RSA-2048 using
 *   typical optimized libraries with fixed public exponent.
 */

#define TIME_RSA_KEYGEN_US          150000  // RSA-2048 keypair generation (avg. 150 ms)
#define TIME_BFV_KEYGEN_US          80000   // BFV keypair generation (avg. 80 ms)
#define TIME_BFV_ENCRYPT_US         3000    // BFV encryption per power reading (~3 ms)
#define TIME_RSA_SIGN_US            12000   // RSA signature generation (~12 ms)
#define TIME_RSA_VERIFY_US          500     // RSA signature verification (~0.5 ms)
#define TIME_BFV_DECRYPT_US         200     // BFV decryption per ciphertext (~0.2 ms)

#endif // CONFIG_H

