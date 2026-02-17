#pragma once

#include "storage/storage_manager.h"
#include <filesystem>

class LocalStorage : public StoragePlugin {
public:
    bool initialize(const std::map<std::string, std::string>& config) override;
    bool upload_file(const std::string& local_path, const std::string& remote_path) override;
    bool download_file(const std::string& remote_path, const std::string& local_path) override;
    bool delete_file(const std::string& path) override;
    bool create_directory(const std::string& path) override;
    bool rename(const std::string& old_path, const std::string& new_path) override;
    bool move(const std::string& source, const std::string& destination) override;
    std::vector<std::string> list_files(const std::string& path) override;
    size_t get_file_size(const std::string& path) override;
    std::string get_storage_info() override;
    size_t get_used_space() override;
    size_t get_total_space() override;
    
private:
    std::string base_path_;
    
    std::string get_full_path(const std::string& relative_path);
    size_t calculate_directory_size(const std::filesystem::path& path);
};
