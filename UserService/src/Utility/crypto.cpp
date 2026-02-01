#include "crypto.h"
#include <argon2.h>
#include <random>
#include <stdexcept>
#include <vector>

static constexpr uint32_t t_cost = 2;        // time cost
static constexpr uint32_t m_cost = 1 << 16;  // 64MB
static constexpr uint32_t parallelism = 1;

std::string PasswordHasher::hash(const std::string& password) {
    const size_t SALT_LEN = 16; 
    unsigned char salt[SALT_LEN];
    char encoded[128];

    std::random_device rd;
    for (size_t i = 0; i < SALT_LEN; i++) {
        salt[i] = static_cast<unsigned char>(rd());
    }
    int rc = argon2id_hash_encoded(t_cost, m_cost, parallelism, password.c_str(), password.size(), salt, SALT_LEN, 32, encoded, sizeof(encoded));

    if (rc != ARGON2_OK)
        throw std::runtime_error(argon2_error_message(rc));

    return std::string(encoded);
}

bool PasswordHasher::verify(const std::string& password, const std::string& encoded){
    return argon2id_verify(encoded.c_str(), password.c_str(), password.size()) == ARGON2_OK;
}
