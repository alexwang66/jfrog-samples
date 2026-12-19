#ifndef JAS_CWE_CASES_H
#define JAS_CWE_CASES_H

#include <stddef.h>

/*
 * Intentionally vulnerable fixtures for JFrog Advanced Security (JAS) SAST.
 * Do not reuse these patterns in production code.
 */

/* CWE-120 / CWE-242 — classic buffer overflow via strcpy/strcat/sprintf */
void cwe_120_classic_buffer_overflow(const char *user_input);

/* CWE-78 — OS command injection via system() */
void cwe_78_command_injection(const char *user_cmd);

/* CWE-134 — uncontrolled format string */
void cwe_134_uncontrolled_format_string(const char *user_input);

/* CWE-22 — path traversal via fopen() */
void cwe_22_path_traversal(const char *user_path);

/* CWE-416 — use after free */
void cwe_416_use_after_free(void);

/* CWE-415 — double free */
void cwe_415_double_free(void);

/* CWE-798 — hardcoded credentials */
const char *cwe_798_hardcoded_credentials(void);

/* CWE-338 — insecure random */
unsigned int cwe_338_insecure_random(void);

/* CWE-193 — off-by-one allocation (missing space for NUL) */
char *cwe_193_off_by_one_allocation(const char *user_input);

/* CWE-787 / CWE-129 — tainted write size into a fixed buffer */
void cwe_787_tainted_write_size(const char *user_input, size_t user_size);

/* CWE-789 — allocation size taken from untrusted input */
void *cwe_789_tainted_alloc_size(size_t user_size);

/* CWE-114 — process control via dlopen() of a user-supplied path */
void cwe_114_process_control(const char *user_lib);

/* CWE-327 — weak crypto algorithm (MD5) */
void cwe_327_weak_crypto_md5(const unsigned char *data, size_t len, unsigned char out[16]);

/* CWE-295 — TLS certificate verification disabled */
int cwe_295_improper_certificate_validation(void);

/* CWE-319 — cleartext protocol / hardcoded HTTP endpoint */
const char *cwe_319_insecure_protocol(void);

#endif /* JAS_CWE_CASES_H */
