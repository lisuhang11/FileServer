#include "platform/storage_platform.h"
#include "storage/storage_manager.h"
#include "storage/local_storage.h"
#include "storage/minio_storage.h"
#include <iostream>
#include <sstream>

StoragePlatformManager::StoragePlatformManager() {
    // Add default local storage platform
    std::map<std::string, std::string> local_config;
    local_config["base_path"] = "storage";
    add_platform("local", "local", local_config);
    activate_platform("local");
}

StoragePlatformManager& StoragePlatformManager::get_instance() {
    static StoragePlatformManager instance;
    return instance;
}

bool StoragePlatformManager::add_platform(const std::string& name, const std::string& type, const std::map<std::string, std::string>& config) {
    // Check if platform already exists
    for (const auto& platform : platforms_) {
        if (platform.name == name) {
            return false;
        }
    }
    
    StoragePlatformInfo info;
    info.name = name;
    info.type = type;
    info.config = config;
    info.is_active = false;
    info.used_space = 0;
    info.total_space = 0;
    info.status = "inactive";
    
    platforms_.push_back(info);
    
    // Register with storage manager
    if (type == "local") {
        auto storage = std::make_unique<LocalStorage>();
        storage->initialize(config);
        StorageManager::get_instance().register_plugin(name, std::move(storage));
    } else if (type == "minio") {
        auto storage = std::make_unique<MinIOStorage>();
        storage->initialize(config);
        StorageManager::get_instance().register_plugin(name, std::move(storage));
    }
    
    std::cout << "Added storage platform: " << name << " (" << type << ")" << std::endl;
    return true;
}

bool StoragePlatformManager::remove_platform(const std::string& name) {
    for (auto it = platforms_.begin(); it != platforms_.end(); ++it) {
        if (it->name == name) {
            platforms_.erase(it);
            std::cout << "Removed storage platform: " << name << std::endl;
            return true;
        }
    }
    return false;
}

bool StoragePlatformManager::activate_platform(const std::string& name) {
    for (auto& platform : platforms_) {
        platform.is_active = (platform.name == name);
        platform.status = platform.is_active ? "active" : "inactive";
    }
    
    bool success = StorageManager::get_instance().set_active_plugin(name);
    if (success) {
        std::cout << "Activated storage platform: " << name << std::endl;
        refresh_space_statistics();
    }
    return success;
}

std::vector<StoragePlatformInfo> StoragePlatformManager::list_platforms() {
    refresh_space_statistics();
    return platforms_;
}

StoragePlatformInfo StoragePlatformManager::get_platform_info(const std::string& name) {
    for (const auto& platform : platforms_) {
        if (platform.name == name) {
            return platform;
        }
    }
    return StoragePlatformInfo();
}

bool StoragePlatformManager::update_platform_config(const std::string& name, const std::map<std::string, std::string>& config) {
    for (auto& platform : platforms_) {
        if (platform.name == name) {
            platform.config = config;
            std::cout << "Updated config for platform: " << name << std::endl;
            return true;
        }
    }
    return false;
}

void StoragePlatformManager::refresh_space_statistics() {
    for (auto& platform : platforms_) {
        if (platform.is_active) {
            platform.used_space = StorageManager::get_instance().get_used_space();
            platform.total_space = StorageManager::get_instance().get_total_space();
            platform.status = "active";
        } else {
            platform.status = "inactive";
        }
    }
}

std::string StoragePlatformManager::get_storage_summary() {
    refresh_space_statistics();
    
    std::stringstream ss;
    ss << "Storage Platform Summary:\n";
    
    for (const auto& platform : platforms_) {
        ss << "- " << platform.name << " (" << platform.type << "): ";
        ss << (platform.is_active ? "ACTIVE" : "INACTIVE") << ", ";
        ss << "Used: " << platform.used_space / (1024 * 1024) << "MB, ";
        ss << "Total: " << platform.total_space / (1024 * 1024) << "MB\n";
    }
    
    return ss.str();
}
