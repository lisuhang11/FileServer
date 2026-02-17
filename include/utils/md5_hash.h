#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>

class MD5Hash {
public:
    static std::string calculate(const std::vector<char>& data);
    static std::string calculate(const std::string& file_path);
    static std::string calculate(const char* data, size_t length);
    static bool verify_file(const std::string& file_path, const std::string& expected_md5);
};

class InstantUploadManager {
public:
    static InstantUploadManager& get_instance();
    
    bool check_file_exists(const std::string& md5_hash);
    std::string get_file_path(const std::string& md5_hash);
    void register_file(const std::string& md5_hash, const std::string& file_path);
    
private:
    InstantUploadManager() = default;
    
    std::unordered_map<std::string, std::string> md5_to_path_;
    std::mutex mutex_;
};
