#pragma once

#include <string>
#include <vector>
#include <map>

enum class FileType {
    UNKNOWN,
    IMAGE,
    DOCUMENT,
    TEXT,
    CODE,
    AUDIO,
    VIDEO,
    ARCHIVE,
    DRAWIO
};

struct PreviewInfo {
    FileType file_type;
    std::string mime_type;
    bool can_preview;
    std::string preview_method;
};

class PreviewManager {
public:
    static PreviewManager& get_instance();
    
    PreviewInfo get_preview_info(const std::string& file_path);
    std::string generate_preview(const std::string& file_path, const std::string& preview_dir);
    bool can_preview(const std::string& file_path);
    std::vector<std::string> get_supported_extensions();
    
private:
    PreviewManager();
    
    FileType get_file_type(const std::string& extension);
    std::string get_mime_type(const std::string& extension);
    
    std::map<std::string, FileType> extension_map_;
    std::map<std::string, std::string> mime_map_;
};
