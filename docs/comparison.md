# 2. Comparison with other cryptography libraries

[Docs home](README.md) · [Overview](overview.md) · **Comparison** · [How-to guide](how-to.md) · [Reference](reference.md)

This page compares Amaan with five widely used alternatives: **OpenSSL**, **libsodium**, **Crypto++**, **Botan**, and **Windows CNG** (the `BCrypt*`/`NCrypt*` APIs built into Windows). The goal is to help you choose, not to rank: each library makes different trade-offs.

## Summary table

| | **Amaan** | **OpenSSL 3.x** | **libsodium** | **Crypto++** | **Botan 3** | **Windows CNG** |
|---|---|---|---|---|---|---|
| Language / API | C++ classes and templates | C | C | C++ | C++20 | C (Win32) |
| Platforms | Windows (MSVC) | All major | All major | All major | All major | Windows only |
| Dependencies | None | None (system libs) | None | None | None | Part of the OS |
| Symmetric ciphers | AES-128/256 (CTR) | AES, ChaCha20, many more | XChaCha20, AES-256-GCM | AES and many more | AES, ChaCha20, many more | AES, 3DES, … |
| Authenticated encryption (AEAD) | ✗ | ✓ GCM, CCM, ChaCha20-Poly1305 | ✓ (default) | ✓ GCM, CCM, EAX | ✓ GCM, OCB, SIV, ChaCha20-Poly1305 | ✓ GCM, CCM |
| Public-key algorithms | RSA 1024–4096 | RSA, ECDSA, EdDSA, X25519, … | X25519, Ed25519 only | RSA, DSA, ECC, … | RSA, ECC, post-quantum | RSA, ECDSA, ECDH |
| Hash functions | SHA3-256/512, SHA-1 | SHA-2, SHA-3, BLAKE2, … | BLAKE2b, SHA-2 | SHA-2, SHA-3, BLAKE2, … | SHA-2, SHA-3, BLAKE2, … | SHA-1, SHA-2 |
| Password-based key derivation | SHA3-256, no salt or stretching | PBKDF2, scrypt, Argon2 | Argon2id, scrypt | PBKDF2, scrypt | Argon2, scrypt, PBKDF2 | PBKDF2 |
| Standard RSA padding (PKCS#1 OAEP/PSS) | ✗ (own formats) | ✓ | n/a | ✓ | ✓ | ✓ |
| X.509 certificates | Own format; X.509-style PEM export only | Full (parse, build, verify) | ✗ | Limited | Full, including path validation | Full (via CryptoAPI) |
| Built-in encrypted key store | ✓ with k-of-n passwords | ✗ (PKCS#12 files) | ✗ | ✗ | ✗ | ✓ (key storage providers, TPM) |
| Certificate trust model | ✓ trust roots and chains in the store | ✓ (X.509 stores) | ✗ | ✗ | ✓ | ✓ (system certificate stores) |
| Constant-time / side-channel hardening | ✗ | ✓ | ✓ | Partial | ✓ | ✓ |
| Hardware acceleration (AES-NI, etc.) | ✗ | ✓ | ✓ | ✓ | ✓ | ✓ |
| Formal validation / independent audit | ✗ | FIPS 140 validated module | Independently audited | — | External security reviews | FIPS 140 validated |
| Licence | Owner-defined (no open-source licence in repo) | Apache 2.0 | ISC | Boost 1.0 | BSD-2-Clause | Windows licence |

✓ = supported · ✗ = not supported · n/a = not applicable

## Where Amaan is a good fit

**An application vault out of the box.** Most libraries give you primitives and leave key storage to you. Amaan's `SecuritySystem` + `SecureStore` holds symmetric keys, key pairs and certificates in one encrypted file. Comparable functionality elsewhere usually means combining a cipher, a KDF, a serialization format and your own storage code.

**Shared control through k-of-n passwords.** `PasswordOrganizer` can require 2-of-2, 2-of-3, 3-of-4 or 3-of-5 passwords to open the store. None of the general-purpose libraries above offer this as a ready-made feature. You would normally build it from secret-sharing code or use a hardware security module.

**A self-contained trust model.** Certificates, issuer signatures, trusted roots and chain validation all live inside the same store. An organisation can run its own web of trust (Hammam vouches for Yusuf, Yusuf vouches for Fahd) without operating an X.509 PKI.

**No dependencies, readable code.** The whole library is plain C++ with no external packages, which makes it easy to vendor, step through in a debugger, and study for teaching.

**Uniform stream model.** Encryption, decryption and signing are all `StreamConverter`s working on `InputStream`/`OutputStream`, so code that works on files also works on memory buffers. Crypto++'s filter pipelines follow a similar idea; the C APIs (OpenSSL, libsodium, CNG) do not.

## Where another library is the better choice

**You need to interoperate.** Amaan's RSA encryption and signature formats and its native certificate format are its own. If other software must read your ciphertexts, verify your signatures, or accept your certificates, use **OpenSSL**, **Botan** or **Windows CNG**, which implement PKCS#1, CMS and X.509 as standardised.

**You need tamper detection on encrypted data.** Amaan's AES-CTR provides confidentiality only. **libsodium** (`crypto_secretbox`, `crypto_aead_*`) and the GCM modes in the other libraries detect modification automatically. With Amaan, you must add a signature yourself.

**Your threat model includes password cracking.** Amaan derives the store key with a single SHA3-256 hash. **libsodium** (Argon2id), **Botan** and **OpenSSL** offer memory-hard or iterated KDFs that make offline guessing far more expensive.

**You face network attackers or shared hardware.** The mainstream libraries take care to run in constant time. Amaan's big-integer and AES code does not, so timing or cache attacks against RSA private-key operations are a realistic concern for server-side use.

**You need compliance.** If a contract or regulation calls for FIPS 140 validated cryptography, use **Windows CNG** or the **OpenSSL FIPS provider**.

**You need modern or high-performance algorithms.** Elliptic-curve cryptography (Ed25519, X25519, ECDSA), ChaCha20, post-quantum schemes and hardware-accelerated AES are available in the other libraries but not in Amaan. Amaan's RSA keys are generated with portable big-integer code, so generating 3072- and 4096-bit keys can take noticeably long.

**You need cross-platform builds.** Amaan targets MSVC on Windows. The other open-source libraries build on Linux, macOS, mobile platforms and with GCC/Clang.

## Concept mapping

If you know another library, this table maps its concepts to Amaan.

| Task | Amaan | OpenSSL 3 | libsodium | Windows CNG |
|---|---|---|---|---|
| Random bytes | `FortunaPRNG::GenerateRandomBytes` (after seeding) | `RAND_bytes` | `randombytes_buf` | `BCryptGenRandom` |
| Symmetric encrypt a stream | `AESCipherConverter` | `EVP_EncryptInit_ex` / `Update` / `Final` | `crypto_secretstream_*` | `BCryptEncrypt` |
| Generate an RSA key | `ASymmetricKey::GenerateNew` | `EVP_PKEY_keygen` | n/a | `BCryptGenerateKeyPair` |
| Public-key encrypt | `GetEncryptorFromKey` / `GetEncryptorFromCertificate` | `EVP_PKEY_encrypt` | `crypto_box_seal` | `BCryptEncrypt` (RSA) |
| Sign / verify | `GetSignerFromKey` / `VerifierBase::Verify` | `EVP_DigestSign*` / `EVP_DigestVerify*` | `crypto_sign_*` | `BCryptSignHash` / `BCryptVerifySignature` |
| Hash | `SHA3_256`, `SHA3_512` | `EVP_Digest*` | `crypto_generichash` | `BCryptHash` |
| Password → key | `PasswordOrganizer::GetPasswordHash` | `PKCS5_PBKDF2_HMAC`, `EVP_KDF` | `crypto_pwhash` | `BCryptDeriveKeyPBKDF2` |
| Certificate chain check | `SecureStore::VerifyCertificateTrustedRoot` | `X509_verify_cert` | n/a | `CertGetCertificateChain` |
| Persist keys | `SecuritySystem::SaveStore` | PKCS#12 / PEM files | your own code | key storage providers |

## Combining Amaan with another library

The libraries are not exclusive. Typical combinations:

* Keep Amaan's **store and trust model** for managing an organisation's keys and certificates, and use **OpenSSL** or **CNG** for anything that leaves your system (TLS, standard signatures, S/MIME).
* Seed `FortunaPRNG` from **`BCryptGenRandom`** (see [How-to §2](how-to.md#2-create-and-seed-the-random-generator)), so key generation starts from the operating system's entropy.
* Export key pairs with `SecureStore::SerializeStandardASymmetricKey`. This writes a PKCS#1 PEM `RSA PRIVATE KEY` block, the format OpenSSL and most tools accept, so you can reuse an Amaan-generated key elsewhere. Test the round trip with your target tool first.
