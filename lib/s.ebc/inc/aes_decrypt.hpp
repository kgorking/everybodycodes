namespace aes {
    // Decrypts in place and returns the plaintext with PKCS#7 padding removed.
    std::span<uint8> decrypt(std::span<const uint8> key, std::span<uint8> buf);
}
