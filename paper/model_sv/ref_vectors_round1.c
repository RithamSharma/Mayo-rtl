#include <stdio.h>
#include <stdint.h>
#include "mayo.h"

/* Deterministic test-only randomness: each request receives 00,01,02,... */
int randombytes(unsigned char *out, size_t outlen) {
  for (size_t i = 0; i < outlen; i++) out[i] = (uint8_t)i;
  return 0;
}

int main(void) {
  const mayo_params_t *sets[4] = {&MAYO_1, &MAYO_2, &MAYO_3, &MAYO_5};
  const int ids[4] = {1, 2, 3, 5};
  uint8_t sk[MAYO_5_csk_bytes], pk[MAYO_2_cpk_bytes];
  uint8_t sm[MAYO_5_sig_bytes + 3];
  const uint8_t msg[3] = {'a', 'b', 'c'};
  char name[64];
  for (int s = 0; s < 4; s++) {
    const mayo_params_t *p = sets[s];
    unsigned long long smlen = 0;
    if (mayo_keypair_compact(p, pk, sk) != MAYO_OK) return 1;
    snprintf(name, sizeof(name), "build/round1_ref_pk%d.bin", ids[s]);
    FILE *f = fopen(name, "wb"); if (!f) return 2;
    fwrite(pk, 1, p->cpk_bytes, f); fclose(f);
    if (mayo_sign(p, sm, &smlen, msg, sizeof(msg), sk) != MAYO_OK ||
        smlen != (unsigned long long)(p->sig_bytes + sizeof(msg))) return 3;
    snprintf(name, sizeof(name), "build/round1_ref_sig%d.bin", ids[s]);
    f = fopen(name, "wb"); if (!f) return 4;
    fwrite(sm, 1, p->sig_bytes, f); fclose(f);
  }
  return 0;
}
