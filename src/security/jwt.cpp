#include "security/jwt.h"
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <sstream>
#include <iostream>
#include <iomanip>

std::string JWT::secret_key_ = "ChatIMFileServerSecretKey2026";

std::string JWT::base64_encode(const std::string& input) {
    const std::string base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string result;
    int i = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];
    
    for (size_t pos = 0; pos < input.length();) {
        char_array_3[0] = pos < input.length() ? input[pos++] : 0;
        char_array_3[1] = pos < input.length() ? input[pos++] : 0;
        char_array_3[2] = pos < input.length() ? input[pos++] : 0;
        
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;
        
        for (int j = 0; j < 4; j++) {
            if (pos - 1 < input.length() + j - 3) {
                result += base64_chars[char_array_4[j]];
            } else {
                result += '=';
            }
        }
    }
    
    return result;
}

std::string JWT::base64_decode(const std::string& input) {
    const std::string base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string result;
    int i = 0;
    unsigned char char_array_4[4];
    unsigned char char_array_3[3];
    
    for (size_t pos = 0; pos < input.length();) {
        for (int j = 0; j < 4 && pos < input.length(); j++) {
            char_array_4[j] = base64_chars.find(input[pos++]);
        }
        
        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];
        
        for (int j = 0; j < 3; j++) {
            if (char_array_4[j+1] != 64) {
                result += char_array_3[j];
            }
        }
    }
    
    return result;
}

std::string JWT::hmac_sha256(const std::string& data, const std::string& key) {
    unsigned char* digest = HMAC(EVP_sha256(), key.c_str(), key.length(),
                                (unsigned char*)data.c_str(), data.length(), NULL, NULL);
    
    std::stringstream ss;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)digest[i];
    }
    return ss.str();
}

std::string JWT::encode_payload(const std::map<std::string, std::string>& payload) {
    std::stringstream ss;
    ss << "{";
    bool first = true;
    for (const auto& pair : payload) {
        if (!first) ss << ",";
        ss << "\"" << pair.first << "\":\"" << pair.second << "\"";
        first = false;
    }
    ss << "}";
    return base64_encode(ss.str());
}

std::map<std::string, std::string> JWT::decode_payload(const std::string& encoded) {
    std::map<std::string, std::string> payload;
    std::string decoded = base64_decode(encoded);
    
    // Simple JSON parsing (placeholder)
    // In production, use a proper JSON parser
    std::cout << "Decoded payload: " << decoded << std::endl;
    
    return payload;
}

std::string JWT::generate_token(const std::string& user_id, const std::map<std::string, std::string>& claims, int expire_seconds) {
    std::map<std::string, std::string> payload = claims;
    payload["sub"] = user_id;
    payload["iat"] = std::to_string(time(nullptr));
    payload["exp"] = std::to_string(time(nullptr) + expire_seconds);
    
    std::map<std::string, std::string> header_map;
    header_map["alg"] = "HS256";
    header_map["typ"] = "JWT";
    std::string header = encode_payload(header_map);
    std::string payload_encoded = encode_payload(payload);
    std::string signature = base64_encode(hmac_sha256(header + "." + payload_encoded, secret_key_));
    
    return header + "." + payload_encoded + "." + signature;
}

bool JWT::validate_token(const std::string& token, std::map<std::string, std::string>& claims) {
    size_t first_dot = token.find(".");
    size_t second_dot = token.find(".", first_dot + 1);
    
    if (first_dot == std::string::npos || second_dot == std::string::npos) {
        return false;
    }
    
    std::string header = token.substr(0, first_dot);
    std::string payload_encoded = token.substr(first_dot + 1, second_dot - first_dot - 1);
    std::string signature = token.substr(second_dot + 1);
    
    std::string expected_signature = base64_encode(hmac_sha256(header + "." + payload_encoded, secret_key_));
    if (signature != expected_signature) {
        return false;
    }
    
    claims = decode_payload(payload_encoded);
    return !is_token_expired(token);
}

std::string JWT::get_user_id(const std::string& token) {
    size_t first_dot = token.find(".");
    size_t second_dot = token.find(".", first_dot + 1);
    
    if (first_dot == std::string::npos || second_dot == std::string::npos) {
        return "";
    }
    
    std::string payload_encoded = token.substr(first_dot + 1, second_dot - first_dot - 1);
    std::map<std::string, std::string> claims = decode_payload(payload_encoded);
    
    auto it = claims.find("sub");
    if (it != claims.end()) {
        return it->second;
    }
    
    return "";
}

bool JWT::is_token_expired(const std::string& token) {
    size_t first_dot = token.find(".");
    size_t second_dot = token.find(".", first_dot + 1);
    
    if (first_dot == std::string::npos || second_dot == std::string::npos) {
        return true;
    }
    
    std::string payload_encoded = token.substr(first_dot + 1, second_dot - first_dot - 1);
    std::map<std::string, std::string> claims = decode_payload(payload_encoded);
    
    auto it = claims.find("exp");
    if (it == claims.end()) {
        return true;
    }
    
    time_t expire_time = std::stoll(it->second);
    return time(nullptr) > expire_time;
}
