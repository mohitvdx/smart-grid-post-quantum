#ifndef KEY_MANAGER_H
#define KEY_MANAGER_H

#include "../config.h"

void provision_bfv_keys(int entity_id, char* public_key_out, char* private_key_out);
void provision_dilithium_keys(int entity_id, unsigned char* public_key_out, unsigned char* private_key_out);

#endif // KEY_MANAGER_H
