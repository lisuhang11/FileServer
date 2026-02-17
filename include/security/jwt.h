#pragma once

#include <string>
#include <map>
#include <ctime>

class JWT {
public:
    static std::string generate_token(const std::string& user_id, const std::map<std::string, std::string>& claims, int expire_seconds = 3600);
    static bool validate_token(const std::string& token, std::map<std::string, std::string>& claims);
    static std::string get_user_id(const std::string& token);
    static bool is_token_expired(const std::string& token);
    
private:
    static std::string secret_key_;
    static std::string encode_payload(const std::map<std::string, std::string>& payload);
    static std::map<std::string, std::string> decode_payload(const std::string& encoded);
    static std::string base64_encode(const std::string& input);
    static std::string base64_decode(const std::string& input);
    static std::string hmac_sha256(const std::string& data, const std::string& key);
};
