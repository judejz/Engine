# Security & Compliance Rule

## 1. Crypto and Dependencies
- Do not implement cryptographic primitives in-house.
- Use approved crypto dependency (OpenSSL path in `third_party/openssl`).

## 2. Boundary Validation
- All FFI / JNI / NAPI boundaries must validate null, size, and type before entering C++ core.

## 3. Logging Policy
- No user PII in release logs.
- Keep log levels consistent; debug logs must be stripped or disabled in release policy.

## 4. License Compliance
- First-party source files under `foundation/` and `utils/` must follow repository license-header policy.
