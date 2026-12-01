# 1. Overview

[Docs home](README.md) · **Overview** · [Comparison](comparison.md) · [How-to guide](how-to.md) · [Reference](reference.md)

## What Amaan is for

Amaan gives an application three security properties:

| Property | Question it answers | How Amaan provides it |
|---|---|---|
| **Confidentiality** | Can only the intended people read this data? | AES symmetric encryption and RSA public-key encryption |
| **Authenticity** | Did this data really come from the claimed sender, unmodified? | RSA digital signatures over a SHA3-512 digest |
| **Identity** | Does this public key really belong to the person or organisation it claims? | Digital certificates, signed by issuers and checked against trusted roots |

All the secrets that make this possible (symmetric keys, private keys and certificates) are kept in a **secure store**. The store is encrypted with a key derived from one password, or from several passwords held by different people.

The library is written in standard C++ with no third-party dependencies. It builds as a static library for Windows using Visual Studio.

## Core concepts

### Symmetric keys

A symmetric key is a single secret that both encrypts and decrypts. Amaan uses **AES** with 128-bit or 256-bit keys, run in counter (CTR) mode. AES is fast and suitable for files of any size, but everyone who decrypts needs a copy of the same key. Keys therefore have to be delivered safely. The usual way is to encrypt them with the recipient's public key (see [How-to §10](how-to.md#10-share-a-symmetric-key-with-someone)).

In the library: `SymmetricKey`, `AES_128`, `AES_256`, `BlockCipher`, `AESCipherConverter`, `AESDecipherConverter`.

### Asymmetric key pairs

An asymmetric (RSA) key pair has two halves:

* the **public key**, which anyone may know, encrypts data and verifies signatures;
* the **private key**, which only the owner keeps, decrypts data and creates signatures.

Amaan generates RSA keys of 1024, 2048, 3072 or 4096 bits. Use 2048 bits or more. You can choose a short public exponent (65537), which makes encryption and verification faster without slowing decryption.

In the library: `ASymmetricKey`, `KeyPairGenerator`, `RSAEncryptionConverter`, `RSADecryptionConverter`.

### Digital signatures

To sign, Amaan hashes the document with SHA3-512, adds a random salt and padding, and transforms the result with the signer's private key. Anyone with the signer's public key (usually from their certificate) can check that the document is unchanged and was signed by the holder of that private key.

In the library: `Signer`, `Verifier`, `VerifierBase`.

### Certificates and trust chains

A certificate binds an **owner** (title, details, purpose) and a validity period to the owner's **public key**. An **issuer** signs this information with their own private key.

* A certificate you create from your own key pair is **self-signed**: you are both owner and issuer.
* You can sign someone else's certificate to vouch for them. You then become its issuer.
* You can mark self-signed certificates that you have checked out-of-band as **trusted**. Trust then flows down: a certificate signed by a trusted certificate, or by a certificate that chains up to one, is accepted as well.

For example, suppose Hammam's self-signed certificate is trusted, Hammam signs Yusuf's certificate, and Yusuf signs Fahd's. Fahd's certificate then validates through the chain Fahd → Yusuf → Hammam.

A certificate is fully valid when all three of these hold:
1. the issuer's signature on it is correct;
2. it is trusted itself, or its chain of issuers ends at a trusted certificate;
3. the current time is inside its validity period.

In the library: `Certificate`, `SecureStore::MakeCertificateTrusted`, `SecureStore::VerifyCertificateTrustedRoot`, `SecureStore::GetCertificateChain`.

### The secure store

`SecureStore` is an in-memory collection of symmetric keys, asymmetric keys and certificates, each with a trusted/untrusted flag. `SecuritySystem` saves the whole store to a stream encrypted with AES-256, and loads it back.

### Single and multi-password login

The 256-bit key that encrypts the store comes from `PasswordOrganizer`:

| Mode | Meaning |
|---|---|
| `Mode_1_From_1` | single login: one person, one password |
| `Mode_2_From_2` | both of two passwords are needed |
| `Mode_2_From_3` | any 2 of 3 passwords open the store |
| `Mode_3_From_4` | any 3 of 4 passwords open the store |
| `Mode_3_From_5` | any 3 of 5 passwords open the store |

Multi-password modes suit organisations: no single person can open the store, generate or export keys, or issue certificates alone.

### Randomness

Key generation, IVs, salts and padding all need unpredictable random numbers. Amaan provides `FortunaPRNG`, an implementation of the Fortuna design built on AES-256 and SHA3-256. **The application must seed it**, for example from the operating system's random generator, from user mouse clicks or keystroke timings, or both. The library does not collect entropy on its own. See [How-to §2](how-to.md#2-create-and-seed-the-random-generator).

### Streams and converters

All data flows through a small stream abstraction:

* `InputStream` / `OutputStream`: byte sources and sinks, with `<<` and `>>` for integers, strings, vectors, keys and certificates;
* `FileInputStream`, `FileOutputStream`, `MemoryStream`, `DynamicMemoryStream`: concrete streams;
* `StreamConverter`: anything that transforms an input stream into an output stream. Encryptors, decryptors and signers are all converters, so they work the same way on files and on memory.

## Architecture

```
┌──────────────────────────────────────────────────────────────────────┐
│  Application                                                         │
├──────────────────────────────────────────────────────────────────────┤
│  High level   SecuritySystem ─ SecureStore ─ PasswordOrganizer        │
│               SymmetricKey   ASymmetricKey   Certificate              │
├──────────────────────────────────────────────────────────────────────┤
│  Operations   AESCipherConverter / AESDecipherConverter               │
│  (StreamConverter)  RSAEncryptionConverter / RSADecryptionConverter   │
│               Signer / Verifier                                       │
├──────────────────────────────────────────────────────────────────────┤
│  Primitives   AES_128, AES_256, BlockCipher (CTR)                     │
│               RSA<Bits>, KeyPairGenerator, PrimeGenerator             │
│               SHA3_256, SHA3_512, SHA1_160                            │
│               FortunaPRNG, SimplePRNG                                 │
├──────────────────────────────────────────────────────────────────────┤
│  Foundation   LongInteger<Bits>, ModInteger<Bits>, IntTools (Montgomery)│
│               Streams, Tools (Base64), exceptions                     │
└──────────────────────────────────────────────────────────────────────┘
```

Most applications only touch the top two layers. The lower layers are public too, for building custom protocols.

## Algorithms at a glance

| Purpose | Algorithm in Amaan | Notes |
|---|---|---|
| Symmetric encryption | AES-128 / AES-256, CTR mode | Random IV per message; bit padding (`0x80 00…`) |
| Public-key encryption | RSA 1024–4096 | OAEP-style padding with SHA-1 masking (Amaan-specific format) |
| Signatures | RSA + SHA3-512 | PSS-style padding with a 4-byte random salt (Amaan-specific format) |
| Hashing | SHA3-256, SHA3-512 (FIPS 202), SHA-1 | SHA-1 is used only inside the RSA padding |
| Random numbers | Fortuna (AES-256 generator, SHA3-256 pools) | Must be seeded by the application |
| Prime generation | Trial division by the first 400 primes + 64 Miller–Rabin rounds | |
| Store encryption | AES-256-CTR, key = SHA3-256 of password(s) | k-of-n threshold via per-combination masks |
| Export formats | Native binary; PEM PKCS#1 private key; PEM X.509-style certificate | See [Reference § Data formats](reference.md#data-formats) |

## Platform and build

* **Compiler:** Microsoft Visual C++ (toolsets v142/v145), Win32 and x64, Unicode character set.
* **Output:** static library `SecurityLib.lib`.
* **Language standard:** C++14 or C++17. Under C++20, `u8"…"` literals become `char8_t` and the library sources no longer compile unless you add `/Zc:char8_t-`.
* **Portability:** the code relies on MSVC-specific behaviour, for example `gmtime_s` and a 2-byte `wchar_t` in password hashing. Treat it as Windows-only.
* **Byte order:** binary serialization uses the machine's native (little-endian) byte order.

## Security considerations

Amaan is a compact, readable implementation. Unlike mainstream libraries, it has not been independently audited. Keep these points in mind when you design with it:

1. **No built-in integrity for AES encryption.** CTR mode hides data but does not detect tampering. A wrong key is usually caught by the padding check, but not always. To detect tampering, also sign the data (or the ciphertext).
2. **Password-derived keys are not stretched.** The store key is a plain SHA3-256 of the password(s), with no salt or iteration count. Use long, unusual passphrases, and keep store files out of attackers' reach.
3. **Big-integer arithmetic is not constant-time.** RSA operations may leak timing information. Avoid exposing private-key operations to remote attackers who can measure response times.
4. **Custom padding formats.** RSA encryption and signature outputs are only readable by Amaan, not by OpenSSL or other PKCS#1 implementations.
5. **Seeding is your job.** An unseeded `FortunaPRNG` throws `PRNGException`. A poorly seeded one produces guessable keys. `SimplePRNG` is for tests only.
6. **Validity periods are not checked automatically.** Certificate validation in the store checks signatures and trust, but not dates. Your application must compare the current time with `getFromTime()` and `getToTime()`.

The [comparison](comparison.md) discusses these trade-offs against other libraries.
