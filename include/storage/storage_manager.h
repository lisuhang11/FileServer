#pragma once

#include <string>
#include <vector>
#include <memory>
#include <map>

class StoragePlugin {
public:
    virtual ~StoragePlugin() = default;
    
    virtual bool initialize(const std::map<std::string, std::string>& config) = 0;
    virtual bool upload_file(const std::string& local_path, const std::string& remote_path) = 0;
    virtual bool download_file(const std::string& remote_path, const std::string& local_path) = 0;
    virtual bool delete_file(const std::string& path) = 0;
    virtual bool create_directory(const std::string& path) = 0;
    virtual bool rename(const std::string& old_path, const std::string& new_path) = 0;
    virtual bool move(const std::string& source, const std::string& destination) = 0;
    virtual std::vector<std::string> list_files(const std::string& path) = 0;
    virtual size_t get_file_size(const std::string& path) = 0;
    virtual std::string get_storage_info() = 0;
    virtual size_t get_used_space() = 0;
    virtual size_t get_total_space() = 0;
};

class StorageManager {
public:
    static StorageManager& get_instance();
    
    bool register_plugin(const std::string& name, std::unique_ptr<StoragePlugin> plugin);
    bool set_active_plugin(const std::string& name);
    StoragePlugin* get_active_plugin();
    
    // Delegate methods to active plugin
    bool upload_file(const std::string& local_path, const std::string& remote_path);
    bool download_file(const std::string& remote_path, const std::string& local_path);
    bool delete_file(const std::string& path);
    bool create_directory(const std::string& path);
    bool rename(const std::string& old_path, const std::string& new_path);
    bool move(const std::string& source, const std::string& destination);
    std::vector<std::string> list_files(const std::string& path);
    size_t get_file_size(const std::string& path);
    std::string get_storage_info();
    size_t get_used_space();
    size_t get_total_space();
    
private:
    StorageManager() = default;
    
    std::map<std::string, std::unique_ptr<StoragePlugin>> plugins_;
    StoragePlugin* active_plugin_ = nullptr;
    std::string active_plugin_name_;
};
