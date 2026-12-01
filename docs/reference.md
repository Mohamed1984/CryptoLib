# 4. User reference

[Docs home](README.md) · [Overview](overview.md) · [Comparison](comparison.md) · [How-to guide](how-to.md) · **Reference**

This reference lists every public type in `SecurityLib`, grouped by layer. For task-oriented examples, see the [How-to guide](how-to.md).

**Contents**

* [Conventions](#conventions)
* High level: [SecuritySystem](#securitysystem) · [SecureStore](#securestore) · [PasswordOrganizer](#passwordorganizer) · [SymmetricKey](#symmetrickey) · [ASymmetricKey](#asymmetrickey) · [Certificate](#certificate)
* Operations: [StreamConverter](#streamconverter) · [AES converters and filters](#aes-converters-and-filters) · [RSA converters](#rsa-converters) · [Signer and Verifier](#signer-and-verifier)
* Primitives: [AES](#aes-aes_128-aes_256) · [BlockCipher](#blockcipher) · [RSA](#rsabits) · [KeyPairGenerator](#keypairgeneratorbits) · [PrimeGenerator](#primegeneratorbits) · [Hash functions](#hash-functions) · [Random generators](#random-generators)
* Foundation: [LongInteger](#longintegerbits) · [ModInteger](#modintegerbits) · [IntTools](#inttoolsbits) · [Combination and permutation generators](#combination-and-permutation-generators) · [Streams](#streams) · [Tools](#tools)
* [Enumerations and constants](#enumerations-and-constants)
* [Exceptions](#exceptions)
* [Data formats](#data-formats)
* [Limits](#limits)

---

## Conventions

* **Namespace:** everything is in `namespace Amaan`.
* **Headers:** one header per class in `SecurityLib/`. Keys, certificates and the store are in `SecurityLib/Storage/`.
* **Strings:** `std::string` values (titles, descriptions, passwords) are treated as UTF-8 byte sequences.
* **Big integers in keys:** `std::vector<uint32_t>` holding 32-bit words, **least significant word first**.
* **Ownership:** methods that return `AES&`, `StreamConverter&` or `VerifierBase&` allocate a new object that the caller must `delete`. They are marked **(caller owns)** below.
* **Key buffers:** a "store key" or "password hash" is always a 32-byte (256-bit) `uint8_t` array.
* **Times:** certificate times are `uint64_t` seconds since **2000-01-01 00:00:00**.
* **Destructors** of key, cipher, generator and stream classes overwrite their secret contents with zeros.

---

## High-level API

### SecuritySystem

`#include <SecuritySystem.h>`

Owns one `SecureStore` and handles encrypting it to, and decrypting it from, a stream.

| Member | Description |
|---|---|
| `SecuritySystem()` | Creates an empty store. |
| `void LoadStore(InputStream& in, uint8_t passwordHash[])` | Decrypts with AES-256 using the 32-byte `passwordHash` and **adds** the contents to the current store. Throws `StoreException` if the data is not a store (wrong key or damaged file), or `FormatException` if the encrypted data is corrupt. |
| `void SaveStore(OutputStream& out, uint8_t passwordHash[], RNG& rng)` | Serializes the store and encrypts it with AES-256 using `passwordHash`. A fresh random IV is taken from `rng`. |
| `Certificate CreateCertificate(std::string OwnerTitle, std::string OwnerDetails, std::string Purpose, uint64_t FromTime, uint64_t ToTime, ASymmetricKey ownerKey, RNG& rng)` | Creates a **self-signed** certificate for `ownerKey`, using the next serial number from the store. The certificate is *not* added to the store. |
| `SecureStore& GetStore()` | Access to the store. |
| `bool IsStoreInitialized()` | `true` once `LoadStore` or `SaveStore` has completed successfully. |

### SecureStore

`#include <Storage/SecureStore.h>`

In-memory collection of symmetric keys, asymmetric keys and certificates.

**Adding and removing**

| Member | Description |
|---|---|
| `void AddSymmetricKey(const SymmetricKey& key)` | Throws `StoreItemAlreadyExistsException` if a key with the same key bytes exists. |
| `void AddASymmetricKey(const ASymmetricKey& key)` | Throws `StoreItemAlreadyExistsException` if a key with the same modulus *n* exists. |
| `void AddCertificate(const Certificate& cert)` | Checks the certificate's signature (`FormatException` if invalid). Throws `StoreItemAlreadyExistsException` if the same certificate, or another certificate for the same owner public key, exists. New certificates are untrusted. |
| `void RemoveSymmetricKey(const SymmetricKey& key)` | Does nothing if the key is absent. |
| `void RemoveASymmetricKey(const ASymmetricKey& key)` | Does nothing if the key is absent. |
| `void RemoveCertificate(const Certificate& cert)` | Does nothing if the certificate is absent. |

**Listing and searching**

| Member | Description |
|---|---|
| `const std::set<SymmetricKey>& GetAllSymmetricKeys() const` | Ordered by key bytes. |
| `const std::set<ASymmetricKey>& GetAllASymmetricKeys() const` | Ordered by modulus *n*. |
| `const std::set<StoreCertificate>& GetAllCertificates() const` | Ordered by signature. Each element has `TheCertificate` and `IsTrusted`. |
| `std::set<ASymmetricKey>::const_iterator FindASymmetricKey(const std::vector<uint32_t>& publicKey) const` | Finds the key pair whose modulus equals `publicKey`, typically `cert.getOwnerPublicKey().n`. Returns `GetAllASymmetricKeys().end()` if not found. |
| `std::vector<Certificate> FindCertificate(std::string OwnerTitle) const` | All certificates with this owner title. |
| `std::set<StoreCertificate>::const_iterator FindCertificate(const CertificateSignature& Signature) const` | Finds by signature bytes, or returns `end()`. |
| `std::vector<Certificate> GetCertificateByIssuer(const PublicKeyInfo& IssuerPublicKey) const` | All certificates signed by this issuer key. |
| `bool FindIssuerOfCertificate(const Certificate& thisCert, Certificate& result) const` | Finds the certificate whose owner key is `thisCert`'s issuer key. |

**Trust and validation**

| Member | Description |
|---|---|
| `void MakeCertificateTrusted(const Certificate& cert, bool makeTrusted)` | Sets or clears the trusted flag. Throws `StoreException` if the certificate is not self-signed or not in the store. |
| `bool IsCertificateTrusted(const Certificate& cert) const` | The trusted flag. Throws `StoreException` if the certificate is not in the store. |
| `bool VerifyCertificateTrustedRoot(const Certificate& cert) const` | Walks from `cert` up through its issuers (looked up in the store), checking each signature, until it reaches a trusted certificate (`true`). Returns `false` on a bad signature, a missing issuer, or a loop. Throws `StoreException` if a certificate on the path is not in the store. **Does not check dates.** |
| `std::vector<Certificate> GetCertificateChain(const Certificate& cert)` | The path walked by the method above, starting with `cert`. It ends at the first trusted certificate, or where validation stopped. |

**Other**

| Member | Description |
|---|---|
| `LongInteger<128> GetSerialNumber()` | Increments and returns the store's certificate serial counter. The counter is saved with the store. |
| `void SerializeStandardASymmetricKey(const ASymmetricKey& key, OutputStream& out, RNG& rng)` | Writes the key as an **unencrypted** PEM `RSA PRIVATE KEY` (PKCS#1). Supports 1024–4096-bit keys; throws `StoreException` otherwise. |
| `void SerializeStandardCertificate(const Certificate& cert, OutputStream& out, RNG& rng)` | Writes an X.509-style PEM `CERTIFICATE`. The certificate must be in the store and the **issuer's key pair must be in the store**, because the body is re-signed. Only the owner title is written, as the subject CN. The signature uses Amaan's padding, so standard tools cannot verify it. |
| `operator>>(InputStream&, SecureStore&)` / `operator<<(OutputStream&, SecureStore&)` | Plain (unencrypted) serialization, used by `SecuritySystem`. |

**`StoreCertificate`**: `const Certificate TheCertificate; bool IsTrusted;`

### PasswordOrganizer

`#include <PasswordOrganizer.h>`

Turns one or more passwords into the 32-byte key that encrypts the store.

| Member | Description |
|---|---|
| `PasswordOrganizer(PasswordMode mode)` | See [`PasswordMode`](#enumerations-and-constants). |
| `void SetupPasswords(std::vector<std::string> passwords, RNG& rng)` | **Threshold modes only** (`Mode_2_From_3`, `Mode_3_From_4`, `Mode_3_From_5`). Takes all *n* passwords, creates a random 256-bit store key, and computes one help mask per *k*-combination. Throws `LoginException` unless exactly *n* passwords are given. Does nothing in other modes. |
| `void ProvidePassword(std::string password, int index = 0)` | Supplies the password at position `index` (the position used in `SetupPasswords`). Throws `LoginException` if `index` is out of range. |
| `void GetPasswordHash(uint8_t data[])` | Writes the 32-byte store key. Uses the first *k* provided passwords in index order. Throws `LoginException` if fewer than *k* were provided. |
| `void SavePasswordHelpData(OutputStream& out)` | Writes the help data (threshold modes; writes nothing otherwise). Throws `StreamException` if the stream cannot take it all. |
| `void LoadPasswordHelpData(InputStream& in)` | Reads the help data back. Call it before `GetPasswordHash` when opening a store. Throws `LoginException` if the stream holds less data than expected. |

How the key is derived:
* `Mode_1_From_1`, `Mode_2_From_2`: key = SHA3-256(passwords in index order). No help data.
* Threshold modes: key = SHA3-256(the *k* passwords in index order) ⊕ help mask for that combination.
* `Mode_0_From_0`: key = SHA3-256 of empty input. This is a fixed value, for testing only.

Help data size is 32 × C(*n*, *k*) bytes: 96 for 2-of-3, 128 for 3-of-4, 320 for 3-of-5, and 0 otherwise.

`PasswordOrganizer` objects can be copied and assigned. Copies carry the provided passwords and help data, and the destructor wipes both.

> **Platform note:** each character contributes `sizeof(wchar_t)` bytes to the hash. Store keys are therefore only reproducible on platforms where `wchar_t` is 2 bytes (Windows).

### SymmetricKey

`#include <Storage/SymmetricKey.h>`

A titled AES key.

| Member | Description |
|---|---|
| `static SymmetricKey GenerateNew(std::string title, std::string desc, RNG& rng, SymmetricKeyEnum keyType)` | Random 16-byte (`AES_128_TYPE`) or 32-byte (`AES_256_TYPE`) key. Throws `IllegalVarietyException` for other types. |
| `AES& GetAESFromKey() const` **(caller owns)** | An `AES_128` or `AES_256` object with the key already set. Throws `SecurityException` if the key length is invalid. |
| `std::string getTitle() const` / `getDescription() const` | |
| `std::vector<uint8_t> getKey() const` | The raw key bytes. |
| `static SymmetricKey Deserialize(InputStream& in)` | Reads the [native format](#data-formats). |
| `static SymmetricKey Empty` | An empty key (no title, no bytes). |
| `bool operator<(const SymmetricKey&) const` | Compares key bytes. |
| `operator<<(OutputStream&, const SymmetricKey&)` / `operator>>(InputStream&, SymmetricKey&)` | Native serialization, including the key bytes in the clear. |

The default constructor is private. Obtain keys from `GenerateNew`, `Deserialize`, `Empty`, or by copying.

### ASymmetricKey

`#include <Storage/AsymmetricKey.h>`

A titled RSA key pair.

| Member | Description |
|---|---|
| `static ASymmetricKey GenerateNew(std::string title, std::string desc, RNG& rng, PublicKeyAlgorithm keyType, bool generateShortExponent = true)` | Generates a key pair of `RSA1024`, `RSA2048`, `RSA3072` or `RSA4096` bits. The public exponent is 65537 when `generateShortExponent` is `true`, otherwise a random value coprime to φ(*n*). Throws `IllegalVarietyException` for other sizes (including `RSA512`). |
| `std::string getTitle() const` / `getDescription() const` | |
| `std::vector<uint32_t> getN() const` | Modulus *n*. |
| `std::vector<uint32_t> getD() const` | **Public exponent** (conventionally called *e*). Amaan's naming. |
| `std::vector<uint32_t> getP() const` / `getQ() const` | The two primes (secret). The private exponent is derived from *p*, *q* and the public exponent when needed. |
| `PublicKeyAlgorithm getPublicKeyAlgorithm() const` | Key size. |
| `StreamConverter& GetEncryptorFromKey(RNG& rng) const` **(caller owns)** | RSA encryptor with this public key. Supports 512–4096. |
| `StreamConverter& GetDecryptorFromKey() const` **(caller owns)** | RSA decryptor with this private key. Supports 512–4096. |
| `StreamConverter& GetSignerFromKey(RNG& rng) const` **(caller owns)** | Signer: input = document, output = signature. Supports 1024–4096. |
| `VerifierBase& GetVerifierFromKey() const` **(caller owns)** | Verifier with this public key. Supports 1024–4096. |
| `static ASymmetricKey Deserialize(InputStream& in)` | Reads the native format. |
| `static ASymmetricKey Empty` | An empty key. |
| `bool operator<(const ASymmetricKey&) const` | Compares moduli. |
| `operator<<` / `operator>>` | Native serialization, **including the private primes in the clear**. |

Unsupported sizes in the `Get…FromKey` methods throw `SecurityException`.

### Certificate

`#include <Storage/Certificate.h>`

Binds an owner and a validity period to a public key, signed by an issuer.

| Member | Description |
|---|---|
| `static const int SerialNumberBitSize = 128` | |
| `static Certificate GenerateNew(std::string OwnerTitle, std::string OwnerDetails, std::string Purpose, uint64_t FromTime, uint64_t ToTime, ASymmetricKey ownerKey, LongInteger<128> SerialNumber, RNG& rng)` | Creates a self-signed certificate. `SecuritySystem::CreateCertificate` calls this with the store's serial counter. |
| `void SignMe(ASymmetricKey& signerKey, RNG& rng)` | Makes `signerKey` the issuer and re-signs. Any previous issuer and signature are replaced. Throws `FormatException` for keys smaller than 1024 bits. |
| `bool VerifyMe() const` | `true` if the signature matches the embedded issuer public key. It does not check trust or dates. |
| `bool IsSelfSigned() const` | Owner key equals issuer key. |
| `StreamConverter& GetEncryptorFromCertificate(RNG& rng) const` **(caller owns)** | Encrypts to the certificate owner. |
| `VerifierBase& GetVerifierFromCertificate() const` **(caller owns)** | Verifies signatures made by the certificate owner. |
| `CERT_VERSION getVersion()` | Always `V1`. Note that this method is not `const`. |
| `LongInteger<128> getSerialNumber() const` | |
| `std::string getOwnerTitle() const` / `getOwnerDetails() const` / `getPurpose() const` | |
| `PublicKeyInfo getOwnerPublicKey() const` / `getIssuerPublicKey() const` | |
| `uint64_t getFromTime() const` / `getToTime() const` | Seconds since 2000-01-01. |
| `SIGN_ALGORITHM getSigningAlgorithm() const` | |
| `CertificateSignature getSignature() const` | `std::vector<uint8_t>`, as long as the issuer's key. |
| `static Certificate Deserialize(InputStream& in)` | Reads the native format. |
| `static Certificate Empty` | |
| `bool operator<(const Certificate&) const` | Compares signatures. |
| `operator<<` / `operator>>` | Native serialization. |

**What is signed:** version, serial number, owner title, owner details, purpose, owner public key, from-time, to-time, issuer public key and signing algorithm, serialized in that order (see [Data formats](#data-formats)). The signature uses SHA3-512 with the issuer's RSA key.

**`PublicKeyInfo`**

```cpp
struct PublicKeyInfo {
    PublicKeyAlgorithm    Algorithm;
    std::vector<uint32_t> n;   // modulus
    std::vector<uint32_t> d;   // public exponent
};
```

---

## Operations

### StreamConverter

`#include <StreamConverter.h>`

```cpp
class StreamConverter {
public:
    virtual void operator()(InputStream& in, OutputStream& out) = 0;
    virtual ~StreamConverter();
};
```

Reads `in` to its end and writes the transformed data to `out`. Every encryptor, decryptor and signer implements this interface.

### AES converters and filters

| Class | Header | Description |
|---|---|---|
| `AESCipherConverter(BlockCipher& b, RNG& rng)` | `AESCipherConverter.h` | Converter: plaintext → [AES stream format](#aes-encrypted-stream). Each call uses a fresh random IV. |
| `AESDecipherConverter(BlockCipher& b)` | `AESDecipherConverter.h` | Converter: AES stream → plaintext. |
| `AESOutputFilter(OutputStream& out, BlockCipher& cipher, RNG& rng)` | `AESOutputFilter.h` | An `OutputStream` that encrypts everything written to it into `out`. The header is written on construction. `Close()` writes the final padded block and is also called by the destructor. `Reset()` starts a new message with a new IV. |
| `AESInputFilter(InputStream& in, BlockCipher& cipher)` | `AESInputFilter.h` | An `InputStream` that decrypts from `in`. The header is read on construction. `Reset()` reads a new header. Throws `FormatException` when the final padding is invalid (wrong key or corrupt data). |

Use the filters when you need to write typed values directly into an encrypted stream (`filter << myKey;`). Use the converters for whole-stream transforms.

### RSA converters

`#include <RSAEncryptionConverter.h>`, `#include <RSADecryptionConverter.h>`

Normally obtained through `ASymmetricKey` or `Certificate`. Use them directly only for custom key handling.

| Member | Description |
|---|---|
| `RSAEncryptionConverter<Bits>(RNG& r)` | |
| `void SetParameters(PublicKey<Bits> publicKey)` | |
| `operator()(InputStream&, OutputStream&)` | Splits the input into chunks of at most `Bits/8 − 42` bytes. Each chunk becomes a `Bits/8`-byte block in the [RSA block format](#rsa-encrypted-stream). Throws `RSAEncryptionException` on write failure. |
| `RSADecryptionConverter<Bits>()` | |
| `void SetParameters(PublicKey<Bits> publicKey, PrivateKey<Bits> privateKey)` | |
| `operator()(InputStream&, OutputStream&)` | Decrypts whole blocks. Throws `RSADecryptionException` if the input length is not a multiple of `Bits/8` or a block's padding is invalid. |

`RSAConverter<Bits>` is the shared base class. It holds the `RSA<Bits>` engine, the public key, and the mask-generation function.

### Signer and Verifier

`#include <Signer.h>`, `#include <Verifier.h>`

| Member | Description |
|---|---|
| `Signer<Bits>(RNG& r)` | `Bits` ≥ 1024. |
| `void SetParameters(PublicKey<Bits>, PrivateKey<Bits>)` | |
| `operator()(InputStream& document, OutputStream& signature)` | Writes a `Bits/8`-byte [signature](#signature-format). |
| `int Verify(InputStream& document, InputStream& signature)` / `int Verify(InputStream& document, uint8_t signature[])` | Returns `ENCRYPTION_SUCESS` (0) if valid, otherwise `INVALID_SIGNATURE_FORMAT`, `INVALID_SIGNATURE_PADDING2` or `INVALID_SIGNATURE_HASH`. |
| `Verifier<Bits>()` | |
| `void SetParameters(PublicKey<Bits>)` | |
| `bool Verify(InputStream& document, InputStream& signature)` | Reads `Bits/8` bytes of signature. |
| `bool Verify(InputStream& document, uint8_t* signature)` | |
| `VerifierBase` | Abstract interface: `virtual bool Verify(InputStream& document, InputStream& signature) = 0;` |

---

## Primitives

### AES, AES_128, AES_256

`#include <AES_128.h>`, `#include <AES_256.h>`

| Member | Description |
|---|---|
| `void SetKey(const uint8_t Key[])` | 16 bytes for `AES_128`, 32 bytes for `AES_256`. |
| `void Process(uint8_t data[])` | Encrypts one 16-byte block **in place**. Only the forward (encryption) direction exists, which is all CTR mode needs. |

### BlockCipher

`#include <BlockCipher.h>`

AES in counter mode. The counter block is IV bytes 0–7 followed by a 64-bit little-endian block counter that starts at 0.

| Member | Description |
|---|---|
| `BlockCipher(AES& aes)` | The AES object must outlive the `BlockCipher` and must already have its key set. |
| `static const int BlockSize = 16` | |
| `void Begin()` | Resets the block counter to 0. |
| `void SetIV(uint8_t* iv)` / `void GetIV(uint8_t* iv)` | 16-byte IV. |
| `void GenerateIVRandomly(RNG& rng)` | New random IV. |
| `void GetEncipheredIV(uint8_t* iv)` / `void SetEncipheredIV(uint8_t* iv)` | IV ⊕ AES<sub>K</sub>(0¹²⁸), the form stored in stream headers. |
| `void Encipher(const uint8_t* input, uint8_t* output, int length)` | `length` must be a multiple of 16, otherwise `FormatException`. |
| `int EndEncipher(const uint8_t* input, uint8_t* output, int length)` | Encrypts the final data with `0x80 00…` padding. Returns the output length (always a multiple of 16, at least one block). |
| `void Decipher(uint8_t* input, uint8_t* output, int length)` | `length` must be a multiple of 16. |
| `int EndDecipher(uint8_t* input, uint8_t* output, int length)` | Decrypts and strips the padding from the last block. Returns the plaintext length, or −1 for invalid padding. |
| `void SetKey(uint8_t* key, int length)` | Stores a copy of the key (at most 32 bytes, otherwise `SizeException`). Processing uses the key set on the `AES` object. |

### RSA&lt;Bits&gt;

`#include <RSA.h>`

Raw ("textbook") RSA on `Bits/8`-byte little-endian blocks, using Montgomery exponentiation. It adds no padding, so use the converters for real data.

| Member | Description |
|---|---|
| `ErrorCode Encrypt(uint8_t* dataIn, int dataLen, uint8_t* dataOut, PublicKey<Bits> publicKey, uint64_t overflowMask[] = nullptr)` | `dataLen` must be a multiple of `Bits/8` (otherwise `NOT_ALIGNED_BUFFER`). Blocks ≥ *n* are reduced, which is recorded in `overflowMask` if given. |
| `ErrorCode Decrypt(uint8_t* dataIn, int dataLen, uint8_t* dataOut, PublicKey<Bits> publicKey, PrivateKey<Bits> privateKey, uint64_t overflowMask[] = nullptr)` | The private-key operation. |

### KeyPairGenerator&lt;Bits&gt;

`#include <KeyPairGenerator.h>`

| Member | Description |
|---|---|
| `void GenerateKeys(RNG& ran, bool generateShortExponent)` | Generates two `Bits/2`-bit primes, retrying until *n* has exactly `Bits` bits. |
| `PublicKey<Bits> GetPublicKey()` | `{ n, d }`, where `d` is the public exponent. |
| `PrivateKey<Bits> GetPrivateKey()` | `{ p, q }` |

### PrimeGenerator&lt;Bits&gt;

`#include <PrimeGenerator.h>`

| Member | Description |
|---|---|
| `LongInteger<Bits> Generate(RNG& ranGen, int bitSize, bool generateBigInt = true)` | A random odd prime of `bitSize` bits. With `generateBigInt` the top bit is set. Candidates are screened against the product of the first 400 primes, then pass 64 Miller–Rabin rounds using the first 64 primes as bases. |

### Hash functions

`#include <SHA3_256.h>`, `#include <SHA3_512.h>`, `#include <SHA1_160.h>`

All implement `HashGenerator`:

| Member | Description |
|---|---|
| `void WriteData(uint8_t* data, int length)` | Absorbs data. May be called repeatedly. |
| `void EndData()` | Finishes the message. |
| `void GetHashResult(uint8_t* result)` | Copies the digest. |
| `int GetHashResultCount()` | Digest length in bytes. |
| `void Reset()` | Starts a new message. Required before reusing the object after `EndData()`. |

| Class | Digest | Notes |
|---|---|---|
| `SHA3_256` | 32 bytes | FIPS 202 SHA3-256 |
| `SHA3_512` | 64 bytes | FIPS 202 SHA3-512 |
| `SHA1_160` | 20 bytes | Legacy. Used internally by RSA padding. Its `HashGenerator` base is private, so it cannot be used through a `HashGenerator&`. |

### Random generators

`#include <RNG.h>`, `#include <FortunaPRNG.h>`, `#include <SimplePRNG.h>`

`RNG` (abstract): `GenerateRandomBytes(uint8_t* data, int length)`, `uint64_t GenerateInt64()`, `uint32_t GenerateInt32()`.

**`FortunaPRNG`**: cryptographic generator. AES-256 in counter mode produces the output, and the key is replaced after every request. 32 entropy pools are compressed with SHA3-256. As in the Fortuna design, pool *i* contributes to every 2<sup>*i*</sup>-th reseed.

| Member | Description |
|---|---|
| `FortunaPRNG()` | Starts **unseeded**. |
| `void AddRandomEvent(uint8_t sourceId, uint8_t poolId, uint8_t* data, int dataLen)` | Adds 1–32 bytes of entropy to pool `poolId` (0–31). If a pool would reach 128 bytes, it is compressed to a 32-byte hash. `sourceId` is accepted for API compatibility but is not currently mixed in. |
| `void SetCurTime(uint64_t t)` | Supplies the current time in milliseconds. Used to rate-limit reseeds (at most one per 100 ms). |
| `void GenerateRandomBytes(uint8_t* data, int length)` | Reseeds first if pool 0 holds ≥ 64 bytes and the rate limit allows it. Throws `PRNGException` if the generator has never been seeded. |
| `void Init()` | Returns the generator to the unseeded state. |

**`SimplePRNG`**: fast, deterministic, **not cryptographically secure**. `Seed(uint64_t seed)` (default seed 1). Use it for tests and reproducible simulations only.

---

## Foundation

### LongInteger&lt;Bits&gt;

`#include <LongInteger.h>`

Fixed-size unsigned integer of `Bits` bits (a multiple of 32), stored as 32-bit words with the least significant word first. Arithmetic wraps modulo 2<sup>Bits</sup>.

| Group | Members |
|---|---|
| Construction | default (0); `LongInteger(word_t)`; `LongInteger(std::initializer_list<word_t>)`; `LongInteger(const std::vector<uint32_t>&)` (throws `SizeException` if too long) |
| Assignment | from `word_t`; from another `LongInteger<OtherBits>` (truncate or zero-extend); from `std::vector<uint32_t>`; from a **decimal** `std::string` |
| Conversion | `explicit operator std::string()` (decimal); `explicit operator std::vector<uint32_t>()`; `static FromHexString(std::string)` |
| Bytes | `FromByteArray(uint8_t*)` (little-endian, `Bits/8` bytes); `ToByteArray(uint8_t*, bool littleEndian = true) const` |
| Arithmetic | `+ - * / %`, unary `-`, `Power(exp)` (mod 2<sup>Bits</sup>); `FullDivision(divisor, q, r)`; `static multiply(a, b, LongInteger<2*Bits>& full)`; `static multiply(a, b, low, high)`; `Overflow()` (carry/borrow flag of the last `+`/`-`) |
| Bitwise | `&`, `\|`, `^`, `~`, `<<`, `>>`, `<<=`, `>>=`; `SetBit(pos, bool = true)`; `GetBit(pos) const`; `IsEven() const` |
| Comparison | `< <= > >= == !=` with `LongInteger`; `<`, `==`, `!=` with `uint32_t` |
| Random | `GenerateRandomly(RNG&)`; `GenerateRandomly(RNG&, int bitSize)` |
| Constants | `static MAX_VALUE()` |

Most arithmetic operators are non-`const` member functions, so apply them to non-const objects.

### ModInteger&lt;Bits&gt;

`#include <ModInteger.h>`

An integer modulo *P*.

| Member | Description |
|---|---|
| `ModInteger(const LongInteger<Bits>& P, const LongInteger<Bits>& value)` | `value` is reduced mod *P*. |
| `= (LongInteger)`, `+ += - -= * *=`, unary `-` | Modular arithmetic. `+` and `-` also accept a `LongInteger`, and `-` accepts a `uint32_t`. |
| `Power(const ModInteger&)` / `Power(const LongInteger&)` | Modular exponentiation. |
| `== < > <= >=`, `== uint32_t` | Comparison of values. |
| `operator LongInteger<Bits>()`, `operator std::string()`, `GetValue()`, `GetP()`, `IsEven()` | |

### IntTools&lt;Bits&gt;

`#include <IntTools.h>`

Static number-theory helpers.

| Member | Description |
|---|---|
| `CalcGCD(LInt a, LInt p, LInt& d)` | Binary GCD. |
| `CalcGCD(LInt a, LInt p, LInt& d, LInt& m, LInt& n)` | Extended GCD. |
| `MInt GetInverse(MInt& val)` | Modular inverse. Throws `SecurityException` if none exists. |
| `InitMontgomeryMul(LInt n, MontData<Bits>& data)` | Prepares Montgomery arithmetic. *n* must be odd and > 1 (`StoreException` otherwise). |
| `MontQualify`, `MontMultiply`, `MontUnQualify` | Conversion into, multiplication in, and conversion out of Montgomery form. |
| `MontPower(LInt base, LInt power, MontData<Bits>& data)` | *base*<sup>*power*</sup> mod *n*. |

### Combination and permutation generators

`#include <CombinationGenerator.h>`, `#include <PermutationGenerator.h>`

Both derive from `VarietyGenerator`: `operator[](int i)` returns element *i* of the current arrangement, `Next()` advances, `GetCount()` returns the total, and `Reset()` resets the counter.

| Class | Description |
|---|---|
| `CombinationGenerator(uint32_t n, uint32_t k)` | All *k*-element subsets of {0 … *n*−1} in lexicographic order, starting with {0 … *k*−1}. `GetCount()` = C(*n*, *k*). |
| `PermutationGenerator(uint32_t n)` | All orderings of {0 … *n*−1}. `GetCount()` = *n*!. |

Both can be copied; a copy continues from the same arrangement.

### Streams

| Class | Header | Description |
|---|---|---|
| `Stream` | `Stream.h` | Base: `bool EOS()` (end reached), `void Reset()`. |
| `RandomAccessStream` | `Stream.h` | Adds `uint64_t Seek(uint64_t offset, SEEK_OPTION option = Begining)`. With `End`, the offset is ignored. |
| `InputStream` | `InputStream.h` | `int Read(uint8_t* data, int len)` returns the bytes actually read. Typed `>>` (see below). |
| `OutputStream` | `OutputStream.h` | `int Write(const uint8_t* data, int length)` returns the bytes actually written. Typed `<<` (see below). |
| `FileInputStream(std::wstring fileName)` | `FileInputStream.h` | Binary file reader with `Seek`, `Reset` (rewind) and `Close`. Throws `SecurityException` if the file cannot be opened. |
| `FileOutputStream(std::wstring fileName)` | `FileOutputStream.h` | Creates or **truncates** the file. Has `Seek`, `Reset` (seek to 0) and `Close`. Throws `SecurityException` if the file cannot be opened. |
| `MemoryStream(uint8_t* data, int capacity, int fillSize = 0)` | `MemoryStream.h` | Reads and writes a caller-supplied buffer of fixed capacity. Writes beyond the capacity are truncated. `GetSize()`. **The destructor zeroes the first `GetSize()` bytes of the buffer.** |
| `DynamicMemoryStream(int capacity = 0)` | `DynamicMemoryStream.h` | Growable in-memory stream. Reads and writes happen at the current position. Use `Seek(0)` after writing to read the data back. `GetSize()`, `Reserve(int)`. `Reset()` **clears** the contents. |

`MemoryInputStream.h` and `MemoryOutputStream.h` are present in the folder but are not compiled into the library. Use `MemoryStream` or `DynamicMemoryStream` instead.

**Typed operators**

| Type | Encoding |
|---|---|
| `uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`, `float`, `double`, `wchar_t` | Native little-endian bytes |
| `bool` | 1 byte (0 or 1) |
| `std::string` | `uint64_t` length + raw bytes |
| `std::vector<T>` | `uint64_t` count + each element |
| `LongInteger<B>` | `B/8` bytes, little-endian |
| `const char*` (output only) | Raw bytes up to, but not including, the terminator. No length prefix. |
| `out << InputStream&` / `in >> OutputStream&` | Copies the rest of the input stream to the output |

### Tools

`#include <Tools.h>`

| Member | Description |
|---|---|
| `static void Base64Encode(InputStream& in, OutputStream& out)` | Standard Base64 alphabet with `=` padding. Inserts a newline after every 40 output characters. |
| `static void Base64Decode(InputStream& in, OutputStream& out)` | Decodes standard Base64. Spaces, tabs and line breaks are ignored. Throws `FormatException` for invalid characters, misplaced `=` padding or incomplete input. |

---

## Enumerations and constants

| Enumeration | Values |
|---|---|
| `PublicKeyAlgorithm` | `RSA512 = 512`, `RSA1024 = 1024`, `RSA2048 = 2048`, `RSA3072 = 3072`, `RSA4096 = 4096` |
| `SymmetricKeyEnum` | `AES_128_TYPE = 128`, `AES_256_TYPE = 256` |
| `PasswordMode` | `Mode_0_From_0`, `Mode_1_From_1`, `Mode_2_From_2`, `Mode_2_From_3`, `Mode_3_From_4`, `Mode_3_From_5`. Read `Mode_k_From_n` as "*k* of *n* passwords required". |
| `CERT_VERSION` | `V1 = 1` |
| `SIGN_ALGORITHM` | `SHA3_512_RSA_1024 = 0x4567`, `SHA3_512_RSA_2048 = 0x1290`, `SHA3_512_RSA_3072 = 0x6741`, `SHA3_512_RSA_4096 = 0x2156` |
| `SEEK_OPTION` | `Begining`, `Current`, `End` |
| `ErrorCode` (`RSA<Bits>`) | `SUCCESS = 0`, `NOT_ALIGNED_BUFFER = 1` |

`Signer<Bits>::Verify` result codes (macros in `RSAConverter.h`): `ENCRYPTION_SUCESS 0x0`, `INVALID_SIGNATURE_FORMAT 0x5`, `INVALID_SIGNATURE_HASH 0x6`, `INVALID_SIGNATURE_PADDING2 0x8`. The same header also defines `ERROR_NO_SUITABLE_PAYLOAD_CONFIGURATION 0x1`, `ERROR_DECODE_INVALID_INPUT_DATA_SIZE 0x2`, `ERROR_DECODE_INVALID_BLOCK_FORMAT 0x3`, `OUTPUT_BUFFER_INSUFFICIENT 0x4` and `INVALID_SIGNATURE_PADDING1 0x7`.

Type aliases: `CertificateSignature = std::vector<uint8_t>`, `word_t = uint32_t`, `w_word_t = uint64_t`.

---

## Exceptions

`#include <basic.h>`

```
std::exception
└── SecurityException                 const char* what() const noexcept
    ├── RSAEncryptionException        RSA encryption failed (key too small, write error)
    ├── RSADecryptionException        bad input length or padding during RSA decryption
    ├── StoreException                store format, trust or lookup errors
    │   └── StoreItemAlreadyExistsException
    ├── LoginException                too few passwords, bad password index
    ├── StreamException               a stream could not accept all data
    ├── FormatException               bad block length, unsupported signing key size, invalid certificate
    ├── IllegalVarietyException       unsupported key size requested
    ├── SizeException                 size mismatch
    └── PRNGException                 random generator used before being seeded
```

* `SecurityException::what()` overrides `std::exception::what()` and returns a UTF-8 message, mostly in Arabic. The message is available whether you catch `SecurityException&` or `std::exception&`.
* Messages are meant for people. Use the exception **type**, not the text, for program logic.

---

## Data formats

All multi-byte integers are little-endian. Strings and vectors use the encodings in [Typed operators](#streams).

### Native key and certificate formats

| Object | Layout |
|---|---|
| `SymmetricKey` | `string Title` · `string Description` · `vector<uint8_t> Key` |
| `ASymmetricKey` | `uint32 algorithm` · `string Title` · `string Description` · `vector<uint32> n` · `vector<uint32> d` (public exponent) · `vector<uint32> p` · `vector<uint32> q` |
| `PublicKeyInfo` | `uint32 algorithm` · `vector<uint32> n` · `vector<uint32> d` |
| `Certificate` | `uint8 version` · `16-byte serial` · `string OwnerTitle` · `string OwnerDetails` · `string Purpose` · `PublicKeyInfo owner` · `uint64 FromTime` · `uint64 ToTime` · `PublicKeyInfo issuer` · `uint16 signAlgorithm` · `vector<uint8> Signature` |

The signed portion of a certificate is everything before `Signature`.

### Store

Before encryption:

```
uint64   magic = 0xDA2B7C5219642106
16 bytes certificate serial counter
uint32   count  + count × SymmetricKey
uint32   count  + count × ASymmetricKey
uint32   count  + count × (Certificate + bool trusted)
```

The file on disk is this data in the [AES stream format](#aes-encrypted-stream), keyed with the 32-byte password hash.

### AES encrypted stream

```
16 bytes   IV ⊕ AES_K(0¹²⁸)
N bytes    AES-CTR( plaintext ‖ 0x80 ‖ 0x00 … ),  N = 16 × (⌊len/16⌋ + 1)
```

The CTR counter block is `IV[0..7] ‖ uint64 counter` (little-endian), with the counter starting at 0. There is no authentication tag.

### RSA encrypted stream

A sequence of *k*-byte blocks (*k* = key bits / 8). Each block carries up to *k* − 42 message bytes *M*:

```
DB   = M ‖ 0x01 ‖ 0x00 … ‖ SHA-1("")            (k − 21 bytes)
seed = 20 random bytes
EM   = (DB ⊕ mask(seed)) ‖ (seed ⊕ mask(maskedDB)) ‖ 0x00
block = RSA_public(EM)                            (little-endian integer)
```

`mask` is an Amaan-specific SHA-1-based mask function. It is not PKCS#1 MGF1, so the format is not compatible with standard RSA-OAEP.

### Signature format

One *k*-byte block:

```
mHash = SHA3-512(document)
salt  = 4 random bytes
H     = SHA3-512(56 43 19 B2 ‖ mHash ‖ salt)
DB    = 18 F3 AB E3 ‖ 0x00 … ‖ salt                (k − 65 bytes)
EM    = (DB ⊕ mask(H)) ‖ H ‖ 0x01
signature = RSA_private(EM)                        (little-endian integer)
```

### PEM exports

| Method | Output |
|---|---|
| `SerializeStandardASymmetricKey` | `-----BEGIN RSA PRIVATE KEY-----` with a Base64-encoded PKCS#1 `RSAPrivateKey` (version, n, e, d, p, q, dP, dQ, qInv). **Unencrypted.** |
| `SerializeStandardCertificate` | `-----BEGIN CERTIFICATE-----` with an X.509 v3-style structure: serial, issuer CN (the issuer's owner title), validity (UTC; `UTCTime` for 1950–2049, otherwise `GeneralizedTime`), subject CN (owner title), RSA public key, and issuer/subject unique IDs (`[1]`/`[2]` implicit bit strings). Lengths use minimal DER encoding. The signature is in Amaan's format. |

---

## Limits

| Item | Limit |
|---|---|
| AES key | 16 or 32 bytes |
| RSA key sizes | generation: 1024–4096; encrypt/decrypt: 512–4096; sign/verify/certificates: 1024–4096 |
| RSA message bytes per block | *k* − 42 (e.g. 86 for RSA-1024, 214 for RSA-2048, 470 for RSA-4096) |
| Signature size | *k* bytes |
| Store key / password hash | 32 bytes |
| Fortuna event size | 1–32 bytes per call; pools 0–31; pool 0 needs ≥ 64 bytes to seed |
| Certificate serial number | 128 bits, per store |
| Certificate times | `uint64` seconds since 2000-01-01 |
| Single `Read`/`Write` call, memory streams | `int` lengths; keep `DynamicMemoryStream` contents under 2 GB |
| Platform | MSVC on Windows; native little-endian serialization |
