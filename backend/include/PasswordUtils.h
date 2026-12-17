
#pragma once

#include <string>

namespace PasswordUtils
{
    // Generate a random salt
    std::string generateSalt();

    // Hash password using PBKDF2
    std::string hashPassword(
        const std::string& password,
        const std::string& salt
    );

    // Verify password
    bool verifyPassword(
        const std::string& password,
        const std::string& salt,
        const std::string& storedHash
    );
}
