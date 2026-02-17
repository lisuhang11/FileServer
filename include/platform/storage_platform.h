#pragma once

#include <string>
#include <vector>
#include <map>

struct StoragePlatformInfo {
    std::string name;
    std::string type;
    std::map<std::string, std::string> config;
    bool is_active;
    size_t used_space;
    size_t total_space;
    std::string status;
};

class StoragePlatformManager {
public:
    static StoragePlatformManager& get_instance();
    
    bool add_platform(const std::string& name, const std::string& type, const std::map<std::string, std::string>& config);
    bool remove_platform(const std::string& name);
    bool activate_platform(const std::string& name);
    std::vector<StoragePlatformInfo> list_platforms();
    StoragePlatformInfo get_platform_info(const std::string& name);
    bool update_platform_config(const std::string& name, const std::map<std::string, std::string>& config);
    void refresh_space_statistics();
    std::string get_storage_summary();
    
private:
    StoragePlatformManager();
    
    std::vector<StoragePlatformInfo> platforms_;
};
