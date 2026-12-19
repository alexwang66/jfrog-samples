#include "jas_cwe/cwe_cases.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * Scanner fixture. With no arguments the process only prints usage and exits,
 * so a local smoke test does not execute the vulnerable paths.
 */
int main(int argc, char **argv)
{
    unsigned char digest[16];
    char *copy;
    void *block;
    size_t n;

    if (argc < 2) {
        fprintf(stderr, "usage: %s <untrusted-input>\n", argv[0]);
        fprintf(stderr, "This binary contains intentional CWE fixtures for JAS SAST.\n");
        return 0;
    }

    n = strlen(argv[1]);

    cwe_120_classic_buffer_overflow(argv[1]);
    cwe_78_command_injection(argv[1]);
    cwe_134_uncontrolled_format_string(argv[1]);
    cwe_22_path_traversal(argv[1]);
    cwe_416_use_after_free();
    cwe_415_double_free();
    printf("credential: %s\n", cwe_798_hardcoded_credentials());
    printf("token: %u\n", cwe_338_insecure_random());

    copy = cwe_193_off_by_one_allocation(argv[1]);
    free(copy);

    cwe_787_tainted_write_size(argv[1], n);
    block = cwe_789_tainted_alloc_size(n);
    free(block);

    cwe_114_process_control(argv[1]);
    cwe_327_weak_crypto_md5((const unsigned char *)argv[1], n, digest);
    cwe_295_improper_certificate_validation();
    printf("endpoint: %s\n", cwe_319_insecure_protocol());

    return 0;
}
