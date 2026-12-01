# Amaan Security Library (SecurityLib)

Amaan (أمان, "safety") is a self-contained C++ cryptography library. It covers AES encryption, RSA encryption and signatures, SHA-3 hashing, a Fortuna random generator, digital certificates with trust chains, and an encrypted key store protected by one or more passwords. Everything lives in the `Amaan` namespace and builds as a static library (`SecurityLib.lib`) with no third-party dependencies.

## Documentation

| Document | Read it when you want to… |
|---|---|
| [1. Overview](overview.md) | understand what the library does, its building blocks, and how they fit together |
| [2. Comparison with other libraries](comparison.md) | decide whether Amaan, OpenSSL, libsodium, Crypto++, Botan or Windows CNG fits your project |
| [3. How-to guide](how-to.md) | get a concrete task done: seed the RNG, open a store, encrypt a file, sign, issue certificates… |
| [4. User reference](reference.md) | look up a class, method, enum, data format or exception |

## Thirty-second example

```cpp
#include <FortunaPRNG.h>
#include <Storage/SymmetricKey.h>
#include <AESCipherConverter.h>
#include <FileInputStream.h>
#include <FileOutputStream.h>
#include <memory>

using namespace Amaan;

void EncryptFile(FortunaPRNG& rng)          // rng must already be seeded (see how-to §2)
{
    SymmetricKey key = SymmetricKey::GenerateNew("Backups", "AES-256 key for backups",
                                                 rng, AES_256_TYPE);

    std::unique_ptr<AES> aes(&key.GetAESFromKey());   // caller owns the returned object
    BlockCipher cipher(*aes);
    AESCipherConverter encrypt(cipher, rng);

    FileInputStream  in (L"report.pdf");
    FileOutputStream out(L"report.pdf.amaan");
    encrypt(in, out);
}
```

## Repository layout

```
Security/
├── Security.sln            Visual Studio solution
├── SecurityLib/            the library (this documentation)
│   └── Storage/            keys, certificates and the secure store
├── Security/               console test harness (Tests.exe)
└── docs/                   you are here
```
