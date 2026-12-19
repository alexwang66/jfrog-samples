#include "jas_cwe/cwe_cases.h"

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Demonstration-only credential. Not used by any real system. */
static const char kDemoPassword[] = "demo-only-not-a-real-password";

void cwe_120_classic_buffer_overflow(const char *user_input)
{
    char dest[16];

    /* No length check: source can be larger than dest. */
    strcpy(dest, user_input);
    strcat(dest, user_input);
    sprintf(dest, "%s", user_input);
    printf("copied: %s\n", dest);
}

void cwe_78_command_injection(const char *user_cmd)
{
    /* User-controlled string is passed straight to a shell. */
    system(user_cmd);
}

void cwe_134_uncontrolled_format_string(const char *user_input)
{
    printf(user_input);
}

void cwe_22_path_traversal(const char *user_path)
{
    FILE *fp = fopen(user_path, "r");
    if (fp != NULL) {
        fclose(fp);
    }
}

void cwe_416_use_after_free(void)
{
    char *buf = (char *)malloc(32);
    if (buf == NULL) {
        return;
    }
    strcpy(buf, "jas-cwe-demo");
    free(buf);
    /* Use after free. */
    buf[0] = 'X';
    printf("%c\n", buf[0]);
}

void cwe_415_double_free(void)
{
    char *buf = (char *)malloc(32);
    if (buf == NULL) {
        return;
    }
    free(buf);
    free(buf);
}

const char *cwe_798_hardcoded_credentials(void)
{
    return kDemoPassword;
}

unsigned int cwe_338_insecure_random(void)
{
    /* Predictable PRNG used as if it were a security token. */
    return (unsigned int)rand();
}

char *cwe_193_off_by_one_allocation(const char *user_input)
{
    size_t n = strlen(user_input);
    /* Allocates strlen bytes and omits the terminating NUL. */
    char *copy = (char *)malloc(n);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, user_input, n);
    return copy;
}

void cwe_787_tainted_write_size(const char *user_input, size_t user_size)
{
    char dest[32];
    /* Write length comes from the caller and is not bounded by dest. */
    memcpy(dest, user_input, user_size);
    dest[sizeof(dest) - 1] = '\0';
    printf("%s\n", dest);
}

void *cwe_789_tainted_alloc_size(size_t user_size)
{
    return malloc(user_size);
}

void cwe_114_process_control(const char *user_lib)
{
    void *handle = dlopen(user_lib, RTLD_NOW);
    if (handle != NULL) {
        dlclose(handle);
    }
}

const char *cwe_319_insecure_protocol(void)
{
    return "http://example.invalid/login";
}
