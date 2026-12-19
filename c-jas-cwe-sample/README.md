# C JAS CWE Sample

This C project plants intentional CWE weaknesses in `.c` and `.h` files so JFrog Advanced Security (JAS) SAST can be checked against first-party C code.

The patterns are scanner fixtures only. Do not copy them into production code, and do not run `jas_cwe_demo` with untrusted input.

## Quick Start

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./build/jas_cwe_demo
```

OpenSSL development headers are required (`libssl-dev` or Homebrew `openssl`).

## Package, publish, and scan

Build the image, push it to an existing Docker local repository, then scan:

```sh
docker build --build-arg BASE_IMAGE=<base-image> -t c-jas-cwe-sample:1.0.0 .
jf docker scan c-jas-cwe-sample:1.0.0 --server-id <server-id>
docker tag c-jas-cwe-sample:1.0.0 <registry>/<docker-repo>/c-jas-cwe-sample:1.0.0
jf docker push <registry>/<docker-repo>/c-jas-cwe-sample:1.0.0 \
  --server-id <server-id> \
  --build-name c-jas-cwe-sample \
  --build-number 1
jf rt build-publish c-jas-cwe-sample 1 --server-id <server-id>
```

The image contains the packaged `jas_cwe_demo` binary and the C sources. The default entrypoint prints usage and does not run the vulnerable fixtures.

## Scan with JAS

From this directory, run a SAST scan against the configured JFrog Platform:

```sh
jf audit --sast --server-id <server-id>
```

JAS maps C/C++ findings to CWE IDs. Compare the scan output with the table below.

## Planted weaknesses

| CWE | JAS rule (expected) | Location |
| --- | --- | --- |
| CWE-120 | `cpp-classic-buffer-overflow` | `src/cwe_cases.c` `cwe_120_classic_buffer_overflow` |
| CWE-242 | `cpp-dangerous-functions` | `strcpy` / `strcat` / `sprintf` in the same function |
| CWE-78 | `cpp-command-injection` | `cwe_78_command_injection` |
| CWE-134 | `cpp-uncontrolled-format-string` | `cwe_134_uncontrolled_format_string` |
| CWE-22 | `cpp-path-traversal` | `cwe_22_path_traversal` |
| CWE-416 | `cpp-use-after-free` | `cwe_416_use_after_free` |
| CWE-415 | `cpp-double-free` | `cwe_415_double_free` |
| CWE-798 | `cpp-hardcoded-credentials` | `kDemoPassword` |
| CWE-338 | `cpp-insecure-random` | `cwe_338_insecure_random` |
| CWE-193 | `cpp-off-by-one-in-allocation` | `cwe_193_off_by_one_allocation` |
| CWE-787 / CWE-129 | `cpp-write-buffer-size-mismatch` / `cpp-tainted-write-size` | `cwe_787_tainted_write_size` |
| CWE-789 | `cpp-tainted-alloc-size` | `cwe_789_tainted_alloc_size` |
| CWE-114 | `cpp-process-control` | `cwe_114_process_control` |
| CWE-327 | `cpp-weak-crypto-algorithm` | `src/cwe_crypto.c` `MD5` |
| CWE-295 | `cpp-improper-certificate-validation` | `SSL_CTX_set_verify(..., SSL_VERIFY_NONE, ...)` |
| CWE-319 | `cpp-insecure-protocol` | `http://example.invalid/login` |

Declarations live in `include/jas_cwe/cwe_cases.h`. `src/main.c` passes `argv[1]` into the taint-style cases so the data flow is visible to SAST.

## Project Structure

```
c-jas-cwe-sample/
├── CMakeLists.txt
├── Dockerfile
├── include/jas_cwe/cwe_cases.h
├── src/cwe_cases.c
├── src/cwe_crypto.c
├── src/main.c
└── README.md
```

## Running Tests

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

The smoke test runs `jas_cwe_demo` with no arguments. That path prints usage and returns without executing the vulnerable functions.
