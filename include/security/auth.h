#pragma once

#include <string>
#include <map>
#include <vector>

class AuthManager {
public:
    static AuthManager& get_instance();
    
    bool authenticate(const std::string& username, const std::string& password, std::string& token);
    bool validate_token(const std::string& token);
    bool has_permission(const std::string& user_id, const std::string& resource, const std::string& action);
    void logout(const std::string& token);
    
private:
    AuthManager();
    
    std::map<std::string, std::string> user_credentials_;
    std::map<std::string, std::string> active_tokens_;
    std::map<std::string, std::map<std::string, std::vector<std::string>>> permissions_;
};
