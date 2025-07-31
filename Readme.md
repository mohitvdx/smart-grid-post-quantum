# Smart Grid Simulator - Project Documentation

## Project Structure:

```text
smart-grid-simulator/
├── main.c
├── config.h
├── crypto/
│   ├── crypto_utils.h
│   └── crypto_utils.c
├── smart_meter/
│   ├── smart_meter.h
│   └── smart_meter.c
├── fog_node/
│   ├── fog_node.h
│   └── fog_node.c
├── control_center/
│   ├── control_center.h
│   └── control_center.c
└── third_party/
    ├── key_manager.h
    └── key_manager.c
```

## Encryption Algorithm: BFV Homomorphic Encryption Scheme

### Overview

Our system employs the **Brakerski-Fan-Vercauteren (BFV)** scheme for homomorphic encryption to securely aggregate power consumption data within the smart grid. The BFV scheme enables computation on encrypted integer data without decryption, preserving confidentiality throughout data processing.

### Mathematical Foundation

The BFV scheme is built on the hardness of the **Ring Learning With Errors (RLWE)** problem, a lattice-based cryptographic assumption widely regarded as resistant to attacks from classical and quantum adversaries.

#### Key Components

**Plaintext space:** The BFV scheme operates over polynomial rings $R_t = \mathbb{Z}_t[x]/(f(x))$, where $t$ is the plaintext modulus and $f(x)$ is a cyclotomic polynomial (often $f(x) = x^n + 1$ for power-of-two $n$).

**Ciphertext space:** Ciphertexts are elements of $R_q = \mathbb{Z}_q[x]/(f(x))$ for a larger modulus $q \gg t$, chosen to balance noise growth and security.

**Key generation:** The secret key $s \in R_q$ is sampled uniformly or from a small error distribution. The public key consists of a pair $(p_0, p_1)$ computed as:

$$p_0 = - (a \cdot s + e) \mod q, \quad p_1 = a$$

where $a \in R_q$ is uniform random and $e$ is a small error polynomial sampled from a discrete Gaussian or bounded distribution.

**Encryption:** A message polynomial $m \in R_t$ is first lifted to $R_q$ by scaling:

$$m' = \left\lfloor \frac{q}{t} \right\rfloor \cdot m$$

Then, encryption outputs ciphertext $c = (c_0, c_1) \in R_q^2$ as:

$$c_0 = p_0 \cdot u + e_1 + m' \mod q, \quad c_1 = p_1 \cdot u + e_2 \mod q$$

where $u, e_1, e_2$ are small random polynomials.

**Decryption:** Given ciphertext $c = (c_0, c_1)$, the plaintext is recovered by:

$$m' = (c_0 + c_1 \cdot s) \mod q$$

followed by scaling down to $R_t$ via coefficient-wise rounding.

**Homomorphic operations:**
- **Addition:** Component-wise addition of ciphertexts corresponds to addition of plaintexts modulo $t$.
- **Multiplication:** Ciphertexts are multiplied with relinearization and modulus switching to control noise growth, enabling multiplication of plaintexts under encryption.

### Justification for BFV Selection

**Exact Integer Arithmetic:** BFV supports exact modular arithmetic over integers, crucial for precise aggregation of power measurements where fractional errors cannot be tolerated.

**Post-Quantum Security:** The RLWE assumption provides strong security guarantees against quantum adversaries, ensuring future-proof confidentiality for the smart grid data.

**Mature and Efficient Implementations:** The BFV scheme is well-supported by optimized libraries such as Microsoft SEAL and OpenFHE, enabling practical deployment with performance optimizations.

## Implementation Notes

The system architecture follows a hierarchical approach where smart meters encrypt consumption data using BFV, fog nodes perform homomorphic aggregation operations, and the control center manages the overall system while maintaining cryptographic keys through the third-party key manager component.

## Security Considerations

- All cryptographic operations are performed using industry-standard parameters
- Key management is handled through a dedicated secure component
- The system maintains end-to-end encryption throughout the data processing pipeline
- Noise management techniques are employed to ensure computational correctness over multiple homomorphic operations