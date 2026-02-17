#include "management/file_manager.h"
#include "storage/storage_manager.h"
#include "utils/md5_hash.h"
#include <sstream>
#include <iomanip>

FileManager& FileManager::get_instance() {
    static FileManager instance;
    return instance;
}

bool FileManager::create_directory(const std::string& path) {
    return StorageManager::get_instance().create_directory(path);
}

bool FileManager::rename(const std::string& old_path, const std::string& new_path) {
    return StorageManager::get_instance().rename(old_path, new_path);
}

bool FileManager::move(const std::string& source, const std::string& destination) {
    return StorageManager::get_instance().move(source, destination);
}

bool FileManager::delete_file(const std::string& path, bool move_to_recycle) {
    if (move_to_recycle) {
        // TODO: Implement recycle bin logic
        // For now, just delete directly
    }
    return StorageManager::get_instance().delete_file(path);
}

std::vector<FileInfo> FileManager::list_files(const std::string& path) {
    std::vector<FileInfo> files;
    std::vector<std::string> file_names = StorageManager::get_instance().list_files(path);
    
    for (const std::string& name : file_names) {
        FileInfo info;
        info.name = name;
        info.path = path + "/" + name;
        info.size = StorageManager::get_instance().get_file_size(info.path);
        info.is_directory = false; // TODO: Detect if it's a directory
        info.created_time = time(nullptr); // TODO: Get actual times
        info.modified_time = time(nullptr);
        files.push_back(info);
    }
    
    return files;
}

FileInfo FileManager::get_file_info(const std::string& path) {
    FileInfo info;
    size_t last_slash = path.find_last_of("/");
    if (last_slash != std::string::npos) {
        info.name = path.substr(last_slash + 1);
    } else {
        info.name = path;
    }
    info.path = path;
    info.size = StorageManager::get_instance().get_file_size(path);
    info.is_directory = false; // TODO: Detect if it's a directory
    info.created_time = time(nullptr); // TODO: Get actual times
    info.modified_time = time(nullptr);
    return info;
}

bool FileManager::file_exists(const std::string& path) {
    // TODO: Implement proper existence check
    size_t size = StorageManager::get_instance().get_file_size(path);
    return size > 0;
}

std::string FileManager::generate_share_link(const std::string& path, int expire_seconds) {
    time_t expire_time = time(nullptr) + expire_seconds;
    std::string data = path + "|" + std::to_string(expire_time);
    std::string token = MD5Hash::calculate(data);
    
    std::stringstream ss;
    ss << "share/" << token << "?path=" << path << "&expire=" << expire_time;
    return ss.str();
}

bool FileManager::validate_share_link(const std::string& share_link) {
    // TODO: Implement proper share link validation
    return true;
}
