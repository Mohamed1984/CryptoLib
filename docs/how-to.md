# 3. How-to guide

[Docs home](README.md) · [Overview](overview.md) · [Comparison](comparison.md) · **How-to guide** · [Reference](reference.md)

Each recipe below is self-contained and shows the shortest correct code for one task. All snippets assume:

```cpp
using namespace Amaan;
```

and an already-seeded `FortunaPRNG rng` (see §2).

**Contents**

1. [Add the library to your project](#1-add-the-library-to-your-project)
2. [Create and seed the random generator](#2-create-and-seed-the-random-generator)
3. [Create a secure store protected by passwords](#3-create-a-secure-store-protected-by-passwords)
4. [Open an existing store](#4-open-an-existing-store)
5. [Generate and manage symmetric keys](#5-generate-and-manage-symmetric-keys)
6. [Encrypt and decrypt a file with a symmetric key](#6-encrypt-and-decrypt-a-file-with-a-symmetric-key)
7. [Encrypt and decrypt text or in-memory data](#7-encrypt-and-decrypt-text-or-in-memory-data)
8. [Generate an RSA key pair](#8-generate-an-rsa-key-pair)
9. [Encrypt for a recipient and decrypt with your private key](#9-encrypt-for-a-recipient-and-decrypt-with-your-private-key)
10. [Share a symmetric key with someone](#10-share-a-symmetric-key-with-someone)
11. [Sign a file and verify a signature](#11-sign-a-file-and-verify-a-signature)
12. [Create your own certificate](#12-create-your-own-certificate)
13. [Exchange certificates](#13-exchange-certificates)
14. [Vouch for someone else's certificate](#14-vouch-for-someone-elses-certificate)
15. [Establish trust and validate a certificate](#15-establish-trust-and-validate-a-certificate)
16. [Back up and export keys and certificates](#16-back-up-and-export-keys-and-certificates)
17. [Hash data](#17-hash-data)
18. [Handle errors and release resources](#18-handle-errors-and-release-resources)

---

## 1. Add the library to your project

1. Open `Security.sln` in Visual Studio and build the **SecurityLib** project for your platform (Win32 or x64) and configuration. The output is `SecurityLib.lib` in `Debug\`, `Release\`, `x64\Debug\` or `x64\Release\` under the solution folder.
2. In your own project:
   * add the `SecurityLib` folder to **C/C++ → Additional Include Directories**;
   * add `SecurityLib.lib` to **Linker → Input → Additional Dependencies**, or add a project reference to `SecurityLib` if it is in the same solution;
   * use the same platform, configuration and runtime library (`/MD` or `/MT`) as the library.
3. Include the headers you need. Storage classes live in the `Storage` sub-folder:

```cpp
#include <SecuritySystem.h>        // also brings in Storage/SecureStore.h
#include <PasswordOrganizer.h>
#include <FortunaPRNG.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <DynamicMemoryStream.h>
#include <AESCipherConverter.h>
#include <AESDecipherConverter.h>
#include <Verifier.h>
```

---

## 2. Create and seed the random generator

`FortunaPRNG` generates every key, IV and salt. It does **not** gather entropy by itself, so your application must feed it before first use.

**Rule:** pool 0 must hold **at least 64 bytes** when random data is first requested. Otherwise `GenerateRandomBytes` throws `PRNGException`. Each `AddRandomEvent` call accepts 1–32 bytes. If a pool would reach 128 bytes, it is compressed into a 32-byte hash, so add between 64 and 127 bytes in total to be sure the rule is met.

Seed from the operating system (recommended):

```cpp
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")

void SeedFromOS(FortunaPRNG& rng)
{
    uint8_t seed[32];
    for (int i = 0; i < 2; i++)                     // 2 × 32 = 64 bytes into pool 0
    {
        BCryptGenRandom(nullptr, seed, sizeof seed, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
        rng.AddRandomEvent(/*sourceId*/ 0, /*poolId*/ 0, seed, sizeof seed);
    }
    SecureZeroMemory(seed, sizeof seed);
}

FortunaPRNG rng;
SeedFromOS(rng);
```

You can also mix in user-generated events, such as the positions and timings of mouse clicks the user makes in a box. Use a different `sourceId` for each source:

```cpp
void OnMouseClick(FortunaPRNG& rng, int x, int y)
{
    uint64_t t = GetTickCount64();
    uint8_t event[4] = { uint8_t(x), uint8_t(y), uint8_t(t), uint8_t(t >> 8) };
    rng.AddRandomEvent(/*sourceId*/ 1, /*poolId*/ 0, event, sizeof event);
}
```

**Good practice**

* Create one `FortunaPRNG` per process, seed it at start-up, and pass it by reference.
* To let the generator reseed later from new events, call `rng.SetCurTime(GetTickCount64())` before generating. A reseed happens only when more than 100 ms have passed since the previous one and pool 0 again holds at least 64 bytes. Each reseed empties the pools.
* The generator is not thread-safe. Guard it with a mutex if several threads use it.
* `SimplePRNG` is a fast, non-cryptographic generator for tests. Never use it to create real keys.

---

## 3. Create a secure store protected by passwords

### Single password

```cpp
SecuritySystem system;
SecureStore& store = system.GetStore();

// ... add keys and certificates (see §5, §8, §12) ...

// Derive the 256-bit store key from the password
PasswordOrganizer org(Mode_1_From_1);
org.ProvidePassword(u8"a long, unusual passphrase");
uint8_t storeKey[32];
org.GetPasswordHash(storeKey);

// Serialize to memory first so a failure cannot leave a half-written file
DynamicMemoryStream buffer;
system.SaveStore(buffer, storeKey, rng);
buffer.Seek(0);

FileOutputStream file(L"C:\\Users\\me\\Documents\\Amaan\\store.db");
file << buffer;
file.Close();

SecureZeroMemory(storeKey, sizeof storeKey);
```

The store key is a SHA3-256 hash of the password. It is not salted or stretched, so the store is only as strong as the passphrase. Before overwriting a store file, consider keeping the old one as a dated backup copy.

### Several passwords (k-of-n)

In the threshold modes (`Mode_2_From_3`, `Mode_3_From_4`, `Mode_3_From_5`), `SetupPasswords` creates a random store key and some **help data**: one mask per allowed combination of passwords. Save the help data next to the store. The store cannot be opened without it.

```cpp
std::vector<std::string> passwords = { pwdAhmed, pwdSara, pwdOmar };   // indices 0, 1, 2

PasswordOrganizer org(Mode_2_From_3);
org.SetupPasswords(passwords, rng);

// Persist the help data (store it with the same care as the store file)
FileOutputStream help(L"C:\\Users\\me\\Documents\\Amaan\\store.help");
org.SavePasswordHelpData(help);
help.Close();

// Any two passwords, each at its original index, now give the store key
org.ProvidePassword(passwords[0], 0);
org.ProvidePassword(passwords[2], 2);
uint8_t storeKey[32];
org.GetPasswordHash(storeKey);

DynamicMemoryStream buffer;
system.SaveStore(buffer, storeKey, rng);
// ... write buffer to store.db as above ...
```

Notes:
* The **index** you pass to `ProvidePassword` must be the password's position in the vector given to `SetupPasswords`.
* In `Mode_1_From_1` and `Mode_2_From_2`, `SetupPasswords` does nothing and there is no help data. The key is the hash of all passwords in index order.
* **Changing passwords:** run the same steps with the new passwords and save the store again with the new key. In threshold modes, every call to `SetupPasswords` creates a new random store key, so the old help data stops working.

---

## 4. Open an existing store

```cpp
PasswordOrganizer org(Mode_2_From_3);                 // same mode as when it was created

FileInputStream help(L"C:\\Users\\me\\Documents\\Amaan\\store.help");  // threshold modes only
org.LoadPasswordHelpData(help);
help.Close();

org.ProvidePassword(pwdSara, 1);
org.ProvidePassword(pwdOmar, 2);

uint8_t storeKey[32];
org.GetPasswordHash(storeKey);                        // LoginException if too few passwords

SecuritySystem system;                                // always load into a fresh instance
try
{
    FileInputStream file(L"C:\\Users\\me\\Documents\\Amaan\\store.db");
    system.LoadStore(file, storeKey);
}
catch (SecurityException& ex)
{
    // Wrong password(s) or a damaged file. Usually a StoreException.
}
SecureZeroMemory(storeKey, sizeof storeKey);

SecureStore& store = system.GetStore();
```

`LoadStore` *adds* the file's contents to whatever is already in memory, so use a new `SecuritySystem` for each load.

---

## 5. Generate and manage symmetric keys

```cpp
SymmetricKey key = SymmetricKey::GenerateNew(u8"Finance archive",
                                             u8"Encrypts monthly reports",
                                             rng, AES_256_TYPE);   // or AES_128_TYPE
store.AddSymmetricKey(key);       // StoreItemAlreadyExistsException if the same key bytes exist
```

Find a key by title. Titles are not required to be unique, so this returns the first match:

```cpp
const SymmetricKey* FindSymmetricKey(const SecureStore& store, const std::string& title)
{
    for (const SymmetricKey& k : store.GetAllSymmetricKeys())
        if (k.getTitle() == title)
            return &k;
    return nullptr;
}
```

Remove a key with `store.RemoveSymmetricKey(key)`. Changes only reach the disk when you save the store again (§3).

---

## 6. Encrypt and decrypt a file with a symmetric key

```cpp
#include <memory>

// Encrypt
{
    std::unique_ptr<AES> aes(&key.GetAESFromKey());   // you own the returned object
    BlockCipher cipher(*aes);
    AESCipherConverter encrypt(cipher, rng);

    FileInputStream  in (L"report.pdf");
    FileOutputStream out(L"report.pdf.amaan");
    encrypt(in, out);
}

// Decrypt
{
    std::unique_ptr<AES> aes(&key.GetAESFromKey());
    BlockCipher cipher(*aes);
    AESDecipherConverter decrypt(cipher);

    FileInputStream  in (L"report.pdf.amaan");
    FileOutputStream out(L"report.pdf");
    decrypt(in, out);
}
```

* Each encryption starts with a fresh random IV, so encrypting the same file twice gives different output. You can reuse the same `AES`/`BlockCipher` objects for many files.
* The encrypted file is 16 bytes (IV) + 1 to 16 bytes of padding larger than the original.
* **Decrypting with the wrong key usually throws `FormatException`**, because the padding check at the end of the data fails. This is not an integrity check: roughly 1 in 256 wrong keys slips through and produces garbage, and modified ciphertext is not detected. To detect a wrong key or tampering reliably, sign the file as well (§11).

---

## 7. Encrypt and decrypt text or in-memory data

Use `DynamicMemoryStream` instead of files. Writing a `std::string` with `<<` stores its length first, so it can be read back exactly with `>>`.

```cpp
std::unique_ptr<AES> aes(&key.GetAESFromKey());
BlockCipher cipher(*aes);

// Encrypt a string
DynamicMemoryStream plain, encrypted;
plain << std::string(u8"Meet at noon.");
plain.Seek(0);
AESCipherConverter encrypt(cipher, rng);
encrypt(plain, encrypted);

// Decrypt it again
encrypted.Seek(0);
DynamicMemoryStream decrypted;
AESDecipherConverter decrypt(cipher);
decrypt(encrypted, decrypted);
decrypted.Seek(0);
std::string text;
decrypted >> text;
```

To send the ciphertext as text (for example in an email), Base64-encode it:

```cpp
encrypted.Seek(0);
DynamicMemoryStream base64;
Tools::Base64Encode(encrypted, base64);

std::string asText(static_cast<size_t>(base64.GetSize()), '\0');
base64.Seek(0);
base64.Read(reinterpret_cast<uint8_t*>(&asText[0]), static_cast<int>(asText.size()));
```

On the receiving side, decode the text back into bytes and decrypt:

```cpp
DynamicMemoryStream received, ciphertext;
received.Write(reinterpret_cast<const uint8_t*>(asText.data()), static_cast<int>(asText.size()));
received.Seek(0);
Tools::Base64Decode(received, ciphertext);   // ignores line breaks; FormatException on invalid text
ciphertext.Seek(0);
// ... decrypt ciphertext as shown above ...
```

---

## 8. Generate an RSA key pair

```cpp
ASymmetricKey myKey = ASymmetricKey::GenerateNew(
        u8"Hammam – main key",
        u8"Signing and receiving confidential mail",
        rng,
        RSA2048,          // RSA1024, RSA2048, RSA3072 or RSA4096
        true);            // short public exponent 65537 (faster encryption and verification)

store.AddASymmetricKey(myKey);
```

* Generation can take seconds (2048 bits) to minutes (4096 bits). Run it on a worker thread in interactive applications.
* Prefer 2048 bits or more. `RSA512` cannot be generated and throws `IllegalVarietyException`.
* With `false` as the last argument, a random public exponent is chosen instead of 65537.

---

## 9. Encrypt for a recipient and decrypt with your private key

**Sender**, holding the recipient's certificate:

```cpp
std::unique_ptr<StreamConverter> encrypt(&recipientCert.GetEncryptorFromCertificate(rng));

FileInputStream  in (L"letter.txt");
FileOutputStream out(L"letter.txt.rsa");
(*encrypt)(in, out);
```

If you hold the key pair itself, `key.GetEncryptorFromKey(rng)` works the same way.

**Recipient**, holding the matching private key in their store:

```cpp
// Find my key pair from the certificate the sender used
auto it = store.FindASymmetricKey(myCert.getOwnerPublicKey().n);
if (it == store.GetAllASymmetricKeys().end())
    throw SecurityException(u8"Private key not found");

std::unique_ptr<StreamConverter> decrypt(&it->GetDecryptorFromKey());

FileInputStream  in (L"letter.txt.rsa");
FileOutputStream out(L"letter.txt");
(*decrypt)(in, out);
```

RSA works block by block. With a key of *k* bytes, each block carries at most *k* − 42 bytes of data and produces *k* bytes of output (214 → 256 bytes for RSA-2048). It is slow for large data, so for anything beyond a few kilobytes use the hybrid approach in §10.

---

## 10. Share a symmetric key with someone

This is the standard *hybrid* pattern: encrypt the bulk data with a fast AES key, and send that AES key encrypted with the recipient's RSA public key.

**Sender**

```cpp
SymmetricKey sessionKey = SymmetricKey::GenerateNew(u8"For Yusuf", u8"Project files", rng, AES_256_TYPE);

// 1. Encrypt the serialized key with Yusuf's certificate
DynamicMemoryStream serialized;
serialized << sessionKey;            // title, description and key bytes
serialized.Seek(0);

std::unique_ptr<StreamConverter> encrypt(&yusufCert.GetEncryptorFromCertificate(rng));
FileOutputStream keyFile(L"key-for-yusuf.bin");
(*encrypt)(serialized, keyFile);
keyFile.Close();

// 2. Encrypt the actual files with sessionKey (§6) and send both
```

**Recipient (Yusuf)**

```cpp
auto it = store.FindASymmetricKey(myCert.getOwnerPublicKey().n);
std::unique_ptr<StreamConverter> decrypt(&it->GetDecryptorFromKey());

FileInputStream keyFile(L"key-for-yusuf.bin");
DynamicMemoryStream plain;
(*decrypt)(keyFile, plain);
plain.Seek(0);

SymmetricKey received = SymmetricKey::Deserialize(plain);
store.AddSymmetricKey(received);      // then decrypt the files with it (§6)
```

To show that the key really comes from you, sign `key-for-yusuf.bin` as well (§11).

---

## 11. Sign a file and verify a signature

**Sign** with your private key:

```cpp
auto it = store.FindASymmetricKey(myCert.getOwnerPublicKey().n);
std::unique_ptr<StreamConverter> signer(&it->GetSignerFromKey(rng));

FileInputStream  document (L"contract.pdf");
FileOutputStream signature(L"contract.pdf.sig");
(*signer)(document, signature);
```

The signature is exactly as long as the key (256 bytes for RSA-2048). The key must be at least 1024 bits.

**Verify** with the signer's certificate:

```cpp
std::unique_ptr<VerifierBase> verifier(&signerCert.GetVerifierFromCertificate());

FileInputStream document (L"contract.pdf");
FileInputStream signature(L"contract.pdf.sig");
bool authentic = verifier->Verify(document, signature);
```

`authentic == true` proves that the document is unchanged and was signed with the private key matching `signerCert`. It does **not** prove that the certificate is genuine. Validate the certificate as well (§15).

To verify against a signature received as text, decode it into a `DynamicMemoryStream`, call `Seek(0)`, and pass that stream as the second argument.

---

## 12. Create your own certificate

Certificate times are **seconds since 2000-01-01 00:00:00**.

```cpp
#include <ctime>

uint64_t SecondsSince2000(std::time_t t) { return static_cast<uint64_t>(t - 946684800); }  // UTC

uint64_t from = SecondsSince2000(std::time(nullptr));
uint64_t to   = from + 2ull * 365 * 24 * 3600;      // valid for about two years

Certificate myCert = system.CreateCertificate(
        u8"Hammam",                                  // owner title
        u8"Director, Example Organisation",          // owner details
        u8"Signing official letters",                // purpose
        from, to,
        myKey,                                       // its public key goes into the certificate
        rng);

store.AddCertificate(myCert);
store.MakeCertificateTrusted(myCert, true);          // you trust your own certificate
```

* The new certificate is **self-signed**: `myKey` is both owner and issuer.
* `CreateCertificate` takes the next serial number from the store, so save the store afterwards (§3) to persist the counter.
* The store holds at most **one certificate per public key**. `AddCertificate` rejects a second certificate for the same key pair.

---

## 13. Exchange certificates

Certificates contain only public information, so you can publish them freely.

**Export** (native binary format):

```cpp
FileOutputStream out(L"hammam.cert");
out << myCert;
out.Close();
```

**Import:**

```cpp
FileInputStream in(L"yusuf.cert");
Certificate yusufCert = Certificate::Deserialize(in);

if (!yusufCert.VerifyMe())
    throw SecurityException(u8"Certificate signature is invalid");

store.AddCertificate(yusufCert);      // also re-checks the signature and rejects duplicates
```

To send a certificate as text, Base64-encode the binary form (§7).

Before you trust an imported certificate, confirm through a separate channel (phone, in person) that it really belongs to its owner. Comparing a short fingerprint is convenient:

```cpp
std::string Fingerprint(const Certificate& cert)
{
    DynamicMemoryStream ms;
    ms << cert;
    std::vector<uint8_t> bytes(static_cast<size_t>(ms.GetSize()));
    ms.Seek(0);
    ms.Read(bytes.data(), static_cast<int>(bytes.size()));

    SHA3_256 hash;
    hash.WriteData(bytes.data(), static_cast<int>(bytes.size()));
    hash.EndData();
    uint8_t digest[32];
    hash.GetHashResult(digest);

    static const char hex[] = "0123456789ABCDEF";
    std::string s;
    for (int i = 0; i < 8; i++) { s += hex[digest[i] >> 4]; s += hex[digest[i] & 0xF]; }
    return s;                         // e.g. "3F09A1C47B2E5D80"
}
```

---

## 14. Vouch for someone else's certificate

Signing another party's certificate makes you its **issuer**. Anyone who trusts you can then trust that certificate through you.

```cpp
// Your key pair, as a modifiable copy (SignMe needs a non-const key)
ASymmetricKey hammamKey = *store.FindASymmetricKey(myCert.getOwnerPublicKey().n);

Certificate vouched = yusufCert;          // copy of the imported certificate
vouched.SignMe(hammamKey, rng);           // replaces issuer and signature

store.RemoveCertificate(yusufCert);       // only one certificate per public key
store.AddCertificate(vouched);

FileOutputStream out(L"yusuf-signed-by-hammam.cert");
out << vouched;                           // send this back to Yusuf
```

A certificate has exactly **one** issuer at a time. Signing it again replaces the previous issuer.

---

## 15. Establish trust and validate a certificate

```cpp
// 1. Choose your trust anchors: self-signed certificates you have checked yourself
store.MakeCertificateTrusted(hammamCert, true);       // StoreException if not self-signed

// 2. Validate any certificate that is in the store
bool chainOk = store.VerifyCertificateTrustedRoot(fahdCert);   // signatures up to a trusted root

uint64_t now  = SecondsSince2000(std::time(nullptr));
bool timeOk   = now >= fahdCert.getFromTime() && now <= fahdCert.getToTime();

bool valid = chainOk && timeOk;

// 3. Show the chain: fahdCert → issuer → … → trusted root (or where it broke)
std::vector<Certificate> chain = store.GetCertificateChain(fahdCert);
for (const Certificate& c : chain)
    std::cout << c.getOwnerTitle() << (c.IsSelfSigned() ? " (self-signed)" : "") << "\n";
```

* `VerifyCertificateTrustedRoot` and `IsCertificateTrusted` work only on certificates already **in the store**; for any other certificate they throw `StoreException`. Every issuer in the chain must be in the store too.
* Issuers are matched by public key, so importing the issuer's certificate is enough.
* Dates are not checked by the store. Check them yourself, ideally for every certificate in the chain.
* Trust flags are saved and loaded with the store.

---

## 16. Back up and export keys and certificates

### Password-protected key-pair backup (Amaan format)

```cpp
PasswordOrganizer po(Mode_1_From_1);
po.ProvidePassword(backupPassword);
uint8_t k[32];
po.GetPasswordHash(k);

AES_256 aes;
aes.SetKey(k);
BlockCipher cipher(aes);

// Save
DynamicMemoryStream plain;
plain << myKey;
plain.Seek(0);
FileOutputStream out(L"hammam-key.bak");
AESCipherConverter encrypt(cipher, rng);
encrypt(plain, out);
out.Close();

// Restore
FileInputStream in(L"hammam-key.bak");
DynamicMemoryStream restored;
AESDecipherConverter decrypt(cipher);
decrypt(in, restored);
restored.Seek(0);
ASymmetricKey key = ASymmetricKey::Deserialize(restored);
store.AddASymmetricKey(key);

SecureZeroMemory(k, sizeof k);
```

### Standard PEM private key (for use in other tools)

```cpp
FileOutputStream out(L"hammam-private.pem");
store.SerializeStandardASymmetricKey(myKey, out, rng);   // -----BEGIN RSA PRIVATE KEY-----
```

> **Warning:** this file is **not encrypted**. Anyone who reads it gets your private key. Protect or delete it promptly.

### X.509-style PEM certificate

```cpp
FileOutputStream out(L"hammam.pem");
store.SerializeStandardCertificate(myCert, out, rng);    // -----BEGIN CERTIFICATE-----
```

Requirements and limits:
* the certificate must be in the store, and the **issuer's private key** must be in the store too, because the export re-signs the certificate body;
* only the owner title is written, as the subject Common Name. Details and purpose are omitted;
* the signature uses Amaan's own padding, so standard tools cannot verify it. Treat this export as informational.

---

## 17. Hash data

```cpp
SHA3_256 hash;                    // or SHA3_512 for a 64-byte digest
hash.WriteData(data, length);     // call as many times as needed
hash.EndData();

uint8_t digest[32];               // hash.GetHashResultCount() bytes
hash.GetHashResult(digest);

hash.Reset();                     // ready for the next message
```

Hash a whole stream:

```cpp
void HashStream(InputStream& in, HashGenerator& hash, uint8_t* digest)
{
    uint8_t buffer[4096];
    int n;
    while ((n = in.Read(buffer, sizeof buffer)) > 0)
        hash.WriteData(buffer, n);
    hash.EndData();
    hash.GetHashResult(digest);
}
```

---

## 18. Handle errors and release resources

### Exceptions

All library errors derive from `SecurityException`, which derives from `std::exception`. Its `what()` returns a UTF-8 message in Arabic:

```cpp
try
{
    system.LoadStore(file, storeKey);
}
catch (StoreItemAlreadyExistsException& ex) { /* specific first … */ }
catch (SecurityException& ex)
{
    std::string message = ex.what();   // UTF-8 text, suitable for showing to the user
}
catch (std::exception& ex)
{
    // standard-library errors such as std::bad_alloc
}
```

As usual in C++, put the more specific handlers first.

### Objects you must delete

These factory methods return a reference to a newly allocated object that **you own**:

| Method | Returns |
|---|---|
| `SymmetricKey::GetAESFromKey()` | `AES&` |
| `ASymmetricKey::GetEncryptorFromKey(rng)` | `StreamConverter&` |
| `ASymmetricKey::GetDecryptorFromKey()` | `StreamConverter&` |
| `ASymmetricKey::GetSignerFromKey(rng)` | `StreamConverter&` |
| `ASymmetricKey::GetVerifierFromKey()` | `VerifierBase&` |
| `Certificate::GetEncryptorFromCertificate(rng)` | `StreamConverter&` |
| `Certificate::GetVerifierFromCertificate()` | `VerifierBase&` |

Wrap them immediately in `std::unique_ptr`:

```cpp
std::unique_ptr<StreamConverter> signer(&key.GetSignerFromKey(rng));
```

or release them with `delete &obj;` when finished.

### Other good habits

* **Close output files** (`Close()`) before reopening them for reading. Destructors close them too.
* **Wipe secrets you hold yourself**, such as store keys and password buffers, with `SecureZeroMemory`. Library objects (keys, ciphers, generators, streams) zero their own memory in their destructors.
* **Don't share objects across threads** without locking. That includes the RNG, converters and the store.
