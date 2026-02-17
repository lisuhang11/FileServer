#include "security/auth.h"
#include "security/jwt.h"
#include <iostream>

AuthManager::AuthManager() {
    // Initialize default users (placeholder)
    user_credentials_["admin"] = "admin123";
    user_credentials_["user"] = "user123";
    
    // Initialize default permissions
    permissions_["admin"]["files"] = {"read", "write", "delete", "share"};
    permissions_["user"]["files"] = {"read", "write", "share"};
}

AuthManager& AuthManager::get_instance() {
    static AuthManager instance;
    return instance;
}

bool AuthManager::authenticate(const std::string& username, const std::string& password, std::string& token) {
    auto it = user_credentials_.find(username);
    if (it == user_credentials_.end() || it->second != password) {
        return false;
    }
    
    // Generate JWT token
    std::map<std::string, std::string> claims;
    claims["role"] = username == "admin" ? "admin" : "user";
    token = JWT::generate_token(username, claims, 3600);
    
    // Store active token
    active_tokens_[token] = username;
    
    std::cout << "User " << username << " authenticated successfully" << std::endl;
    return true;
}

bool AuthManager::validate_token(const std::string& token) {
    if (active_tokens_.find(token) == active_tokens_.end()) {
        return false;
    }
    
    std::map<std::string, std::string> claims;
    return JWT::validate_token(token, claims);
}

bool AuthManager::has_permission(const std::string& user_id, const std::string& resource, const std::string& action) {
    auto user_it = permissions_.find(user_id);
    if (user_it == permissions_.end()) {
        return false;
    }
    
    auto resource_it = user_it->second.find(resource);
    if (resource_it == user_it->second.end()) {
        return false;
    }
    
    for (const auto& perm : resource_it->second) {
        if (perm == action) {
            return true;
        }
    }
    
    return false;
}

void AuthManager::logout(const std::string& token) {
    auto it = active_tokens_.find(token);
    if (it != active_tokens_.end()) {
        std::cout << "User " << it->second << " logged out" << std::endl;
        active_tokens_.erase(it);
    }
}
