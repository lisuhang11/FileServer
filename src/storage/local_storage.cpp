#include "storage/local_storage.h"
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

bool LocalStorage::initialize(const std::map<std::string, std::string>& config) {
    auto it = config.find("base_path");
    if (it != config.end()) {
        base_path_ = it->second;
    } else {
        base_path_ = "storage";
    }
    
    // Create base directory if not exists
    fs::create_directories(base_path_);
    return true;
}

std::string LocalStorage::get_full_path(const std::string& relative_path) {
    return base_path_ + "/" + relative_path;
}

bool LocalStorage::upload_file(const std::string& local_path, const std::string& remote_path) {
    try {
        std::string full_remote_path = get_full_path(remote_path);
        fs::create_directories(fs::path(full_remote_path).parent_path());
        fs::copy_file(local_path, full_remote_path, fs::copy_options::overwrite_existing);
        return true;
    } catch (...) {
        return false;
    }
}

bool LocalStorage::download_file(const std::string& remote_path, const std::string& local_path) {
    try {
        std::string full_remote_path = get_full_path(remote_path);
        fs::create_directories(fs::path(local_path).parent_path());
        fs::copy_file(full_remote_path, local_path, fs::copy_options::overwrite_existing);
        return true;
    } catch (...) {
        return false;
    }
}

bool LocalStorage::delete_file(const std::string& path) {
    try {
        std::string full_path = get_full_path(path);
        if (fs::exists(full_path)) {
            fs::remove_all(full_path);
        }
        return true;
    } catch (...) {
        return false;
    }
}

bool LocalStorage::create_directory(const std::string& path) {
    try {
        std::string full_path = get_full_path(path);
        fs::create_directories(full_path);
        return true;
    } catch (...) {
        return false;
    }
}

bool LocalStorage::rename(const std::string& old_path, const std::string& new_path) {
    try {
        std::string full_old_path = get_full_path(old_path);
        std::string full_new_path = get_full_path(new_path);
        fs::create_directories(fs::path(full_new_path).parent_path());
        fs::rename(full_old_path, full_new_path);
        return true;
    } catch (...) {
        return false;
    }
}

bool LocalStorage::move(const std::string& source, const std::string& destination) {
    return rename(source, destination);
}

std::vector<std::string> LocalStorage::list_files(const std::string& path) {
    std::vector<std::string> files;
    try {
        std::string full_path = get_full_path(path);
        if (fs::exists(full_path)) {
            for (const auto& entry : fs::directory_iterator(full_path)) {
                files.push_back(entry.path().filename().string());
            }
        }
    } catch (...) {
    }
    return files;
}

size_t LocalStorage::get_file_size(const std::string& path) {
    try {
        std::string full_path = get_full_path(path);
        if (fs::exists(full_path) && fs::is_regular_file(full_path)) {
            return fs::file_size(full_path);
        }
    } catch (...) {
    }
    return 0;
}

std::string LocalStorage::get_storage_info() {
    return "Local Storage: " + base_path_;
}

size_t LocalStorage::calculate_directory_size(const std::filesystem::path& path) {
    size_t size = 0;
    try {
        if (fs::exists(path) && fs::is_directory(path)) {
            for (const auto& entry : fs::recursive_directory_iterator(path)) {
                if (fs::is_regular_file(entry)) {
                    size += fs::file_size(entry);
                }
            }
        }
    } catch (...) {
    }
    return size;
}

size_t LocalStorage::get_used_space() {
    return calculate_directory_size(base_path_);
}

size_t LocalStorage::get_total_space() {
    try {
        fs::space_info space = fs::space(base_path_);
        return space.capacity;
    } catch (...) {
        return 0;
    }
}
