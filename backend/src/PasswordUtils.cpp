
#include "PasswordUtils.h"

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/crypto.h>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <vector>

namespace PasswordUtils
{
    // Convert bytes into hexadecimal string
    std::string toHex(const unsigned char* data, int length)
    {
        std::ostringstream result;

        for (int i = 0; i < length; i++)
        {
            result << std::hex
                   << std::setw(2)
                   << std::setfill('0')
                   << static_cast<int>(data[i]);
        }

        return result.str();
    }

    // Generate secure random salt
    std::string generateSalt()
    {
        unsigned char salt[16];

        if (RAND_bytes(salt, sizeof(salt)) != 1)
        {
            throw std::runtime_error("Salt generation failed!");
        }

        return toHex(salt, sizeof(salt));
    }

    // Hash password using PBKDF2-HMAC-SHA256
    std::string hashPassword(
        const std::string& password,
        const std::string& salt)
    {
        std::vector<unsigned char> hash(32);

        if (PKCS5_PBKDF2_HMAC(
                password.c_str(),
                static_cast<int>(password.length()),
                reinterpret_cast<const unsigned char*>(salt.data()),
                static_cast<int>(salt.length()),
                600000,
                EVP_sha256(),
                static_cast<int>(hash.size()),
                hash.data()) != 1)
        {
            throw std::runtime_error("Password hashing failed!");
        }

        return toHex(hash.data(), static_cast<int>(hash.size()));
    }

    // Verify password
    bool verifyPassword(
        const std::string& password,
        const std::string& salt,
        const std::string& storedHash)
    {
        std::string calculatedHash = hashPassword(password, salt);

if (calculatedHash.size() != storedHash.size())
{
    return false;
}

return CRYPTO_memcmp(
    calculatedHash.data(),
    storedHash.data(),
    storedHash.size()
) == 0;
    }
}
