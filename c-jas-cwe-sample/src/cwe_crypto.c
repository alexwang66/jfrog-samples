#include "jas_cwe/cwe_cases.h"

#include <openssl/md5.h>
#include <openssl/ssl.h>

void cwe_327_weak_crypto_md5(const unsigned char *data, size_t len, unsigned char out[16])
{
    MD5(data, len, out);
}

int cwe_295_improper_certificate_validation(void)
{
    SSL_CTX *ctx = SSL_CTX_new(TLS_client_method());
    if (ctx == NULL) {
        return -1;
    }

    /* Accept any certificate. */
    SSL_CTX_set_verify(ctx, SSL_VERIFY_NONE, NULL);
    SSL_CTX_free(ctx);
    return 0;
}
