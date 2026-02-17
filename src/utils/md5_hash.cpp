#include "utils/md5_hash.h"
#include <openssl/md5.h>
#include <fstream>
#include <sstream>
#include <iomanip>

std::string MD5Hash::calculate(const std::vector<char>& data) {
    return calculate(data.data(), data.size());
}

std::string MD5Hash::calculate(const std::string& file_path) {
    std::ifstream file(file_path, std::ios::binary);
    if (!file) {
        return "";
    }
    
    MD5_CTX md5_ctx;
    MD5_Init(&md5_ctx);
    
    char buffer[4096];
    while (file.read(buffer, sizeof(buffer))) {
        MD5_Update(&md5_ctx, buffer, file.gcount());
    }
    if (file.gcount() > 0) {
        MD5_Update(&md5_ctx, buffer, file.gcount());
    }
    
    unsigned char md5_hash[MD5_DIGEST_LENGTH];
    MD5_Final(md5_hash, &md5_ctx);
    
    std::stringstream ss;
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(md5_hash[i]);
    }
    
    return ss.str();
}

std::string MD5Hash::calculate(const char* data, size_t length) {
    MD5_CTX md5_ctx;
    MD5_Init(&md5_ctx);
    MD5_Update(&md5_ctx, data, length);
    
    unsigned char md5_hash[MD5_DIGEST_LENGTH];
    MD5_Final(md5_hash, &md5_ctx);
    
    std::stringstream ss;
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(md5_hash[i]);
    }
    
    return ss.str();
}

bool MD5Hash::verify_file(const std::string& file_path, const std::string& expected_md5) {
    std::string actual_md5 = calculate(file_path);
    return actual_md5 == expected_md5;
}

InstantUploadManager& InstantUploadManager::get_instance() {
    static InstantUploadManager instance;
    return instance;
}

bool InstantUploadManager::check_file_exists(const std::string& md5_hash) {
    std::lock_guard<std::mutex> lock(mutex_);
    return md5_to_path_.find(md5_hash) != md5_to_path_.end();
}

std::string InstantUploadManager::get_file_path(const std::string& md5_hash) {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = md5_to_path_.find(md5_hash);
    if (it != md5_to_path_.end()) {
        return it->second;
    }
    return "";
}

void InstantUploadManager::register_file(const std::string& md5_hash, const std::string& file_path) {
    std::lock_guard<std::mutex> lock(mutex_);
    md5_to_path_[md5_hash] = file_path;
}
