#include <stdio.h>
#include <stdlib.h>
#include <openssl/evp.h>
#include <openssl/pem.h>

int verify_firmware(const char *firmware,
                    const char *signature,
                    const char *public_key)
{
    FILE *fp;
    EVP_PKEY *key;
    EVP_MD_CTX *ctx;

    unsigned char buffer[4096];
    unsigned char sig[512];

    size_t len;
    size_t siglen;

    fp = fopen(signature, "rb");
    siglen = fread(sig, 1, sizeof(sig), fp);
    fclose(fp);

    fp = fopen(public_key, "r");
    key = PEM_read_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);

    ctx = EVP_MD_CTX_new();

    EVP_DigestVerifyInit(ctx,
                         NULL,
                         EVP_sha256(),
                         NULL,
                         key);

    fp = fopen(firmware, "rb");

    while ((len = fread(buffer, 1, sizeof(buffer), fp)) > 0)
        EVP_DigestVerifyUpdate(ctx, buffer, len);

    fclose(fp);

    int rc = EVP_DigestVerifyFinal(ctx, sig, siglen);

    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(key);

    return rc == 1;
}
