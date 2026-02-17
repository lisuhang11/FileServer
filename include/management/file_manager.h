#pragma once

#include <string>
#include <vector>
#include <ctime>

struct FileInfo {
    std::string name;
    std::string path;
    size_t size;
    bool is_directory;
    time_t created_time;
    time_t modified_time;
};

class FileManager {
public:
    static FileManager& get_instance();
    
    bool create_directory(const std::string& path);
    bool rename(const std::string& old_path, const std::string& new_path);
    bool move(const std::string& source, const std::string& destination);
    bool delete_file(const std::string& path, bool move_to_recycle = true);
    std::vector<FileInfo> list_files(const std::string& path);
    FileInfo get_file_info(const std::string& path);
    bool file_exists(const std::string& path);
    std::string generate_share_link(const std::string& path, int expire_seconds = 3600);
    bool validate_share_link(const std::string& share_link);
    
private:
    FileManager() = default;
};
