#include "key_manager.h"
#include <stdio.h>
#include "../crypto/crypto_utils.h"

void provision_rsa_keys(int entity_id, char* public_key_out, char* private_key_out) {
    (void)entity_id;
    (public_key_out, private_key_out);
}

void provision_bfv_keys(int entity_id, char* public_key_out, char* private_key_out) {
    (void)entity_id;
    generate_bfv_keys(public_key_out, private_key_out);
}

#include "dilithium/dilithium_wrapper.h"

void provision_dilithium_keys(int entity_id, unsigned char* public_key_out, unsigned char* private_key_out) {
    (void)entity_id;
    dilithium5_keypair(public_key_out, private_key_out);
}
