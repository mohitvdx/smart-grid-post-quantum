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
