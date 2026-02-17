#include "preview/preview_manager.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

PreviewManager::PreviewManager() {
    // Image extensions
    std::vector<std::string> image_extensions = {"jpg", "jpeg", "png", "gif", "bmp", "webp", "svg", "tif", "tiff"};
    for (const auto& ext : image_extensions) {
        extension_map_[ext] = FileType::IMAGE;
        mime_map_[ext] = "image/" + ext;
    }
    mime_map_["jpg"] = "image/jpeg";
    mime_map_["svg"] = "image/svg+xml";
    
    // Document extensions
    std::vector<std::string> doc_extensions = {"pdf", "doc", "docx", "xls", "xlsx", "csv", "ppt", "pptx"};
    for (const auto& ext : doc_extensions) {
        extension_map_[ext] = FileType::DOCUMENT;
    }
    mime_map_["pdf"] = "application/pdf";
    mime_map_["doc"] = "application/msword";
    mime_map_["docx"] = "application/vnd.openxmlformats-officedocument.wordprocessingml.document";
    mime_map_["xls"] = "application/vnd.ms-excel";
    mime_map_["xlsx"] = "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
    mime_map_["csv"] = "text/csv";
    mime_map_["ppt"] = "application/vnd.ms-powerpoint";
    mime_map_["pptx"] = "application/vnd.openxmlformats-officedocument.presentationml.presentation";
    
    // Text/Code extensions
    std::vector<std::string> text_extensions = {"txt", "log", "ini", "properties", "yaml", "yml", "conf", "java", "js", "jsx", "ts", "tsx", "py", "c", "cpp", "h", "hpp", "cc", "cxx", "html", "css", "scss", "sass", "less", "vue", "php", "go", "rs", "rb", "swift", "kt", "scala", "json", "xml", "sql", "sh", "bash", "bat", "ps1", "cs", "toml"};
    for (const auto& ext : text_extensions) {
        extension_map_[ext] = FileType::TEXT;
        mime_map_[ext] = "text/plain";
    }
    mime_map_["html"] = "text/html";
    mime_map_["css"] = "text/css";
    mime_map_["js"] = "application/javascript";
    mime_map_["json"] = "application/json";
    mime_map_["xml"] = "application/xml";
    
    // Markdown extensions
    extension_map_["md"] = FileType::TEXT;
    extension_map_["markdown"] = FileType::TEXT;
    mime_map_["md"] = "text/markdown";
    mime_map_["markdown"] = "text/markdown";
    
    // Audio extensions
    std::vector<std::string> audio_extensions = {"mp3", "wav", "flac", "aac", "ogg", "m4a", "wma"};
    for (const auto& ext : audio_extensions) {
        extension_map_[ext] = FileType::AUDIO;
    }
    mime_map_["mp3"] = "audio/mpeg";
    mime_map_["wav"] = "audio/wav";
    mime_map_["flac"] = "audio/flac";
    mime_map_["aac"] = "audio/aac";
    mime_map_["ogg"] = "audio/ogg";
    mime_map_["m4a"] = "audio/mp4";
    mime_map_["wma"] = "audio/x-ms-wma";
    
    // Video extensions
    std::vector<std::string> video_extensions = {"mp4", "avi", "mkv", "mov", "wmv", "flv", "webm"};
    for (const auto& ext : video_extensions) {
        extension_map_[ext] = FileType::VIDEO;
    }
    mime_map_["mp4"] = "video/mp4";
    mime_map_["avi"] = "video/x-msvideo";
    mime_map_["mkv"] = "video/x-matroska";
    mime_map_["mov"] = "video/quicktime";
    mime_map_["wmv"] = "video/x-ms-wmv";
    mime_map_["flv"] = "video/x-flv";
    mime_map_["webm"] = "video/webm";
    
    // Archive extensions
    std::vector<std::string> archive_extensions = {"zip", "rar", "7z", "tar", "gz", "bz2"};
    for (const auto& ext : archive_extensions) {
        extension_map_[ext] = FileType::ARCHIVE;
    }
    mime_map_["zip"] = "application/zip";
    mime_map_["rar"] = "application/x-rar-compressed";
    mime_map_["7z"] = "application/x-7z-compressed";
    mime_map_["tar"] = "application/x-tar";
    mime_map_["gz"] = "application/gzip";
    mime_map_["bz2"] = "application/x-bzip2";
    
    // Other extensions
    extension_map_["drawio"] = FileType::DRAWIO;
    mime_map_["drawio"] = "application/octet-stream";
}

PreviewManager& PreviewManager::get_instance() {
    static PreviewManager instance;
    return instance;
}

FileType PreviewManager::get_file_type(const std::string& extension) {
    auto it = extension_map_.find(extension);
    if (it != extension_map_.end()) {
        return it->second;
    }
    return FileType::UNKNOWN;
}

std::string PreviewManager::get_mime_type(const std::string& extension) {
    auto it = mime_map_.find(extension);
    if (it != mime_map_.end()) {
        return it->second;
    }
    return "application/octet-stream";
}

PreviewInfo PreviewManager::get_preview_info(const std::string& file_path) {
    PreviewInfo info;
    
    std::string extension = fs::path(file_path).extension().string();
    if (!extension.empty() && extension[0] == '.') {
        extension = extension.substr(1);
    }
    
    info.file_type = get_file_type(extension);
    info.mime_type = get_mime_type(extension);
    info.can_preview = info.file_type != FileType::UNKNOWN;
    
    switch (info.file_type) {
        case FileType::IMAGE:
            info.preview_method = "direct";
            break;
        case FileType::DOCUMENT:
        case FileType::TEXT:
            info.preview_method = "render";
            break;
        case FileType::AUDIO:
        case FileType::VIDEO:
            info.preview_method = "player";
            break;
        case FileType::ARCHIVE:
            info.preview_method = "extract";
            break;
        case FileType::DRAWIO:
            info.preview_method = "drawio";
            break;
        default:
            info.preview_method = "none";
            break;
    }
    
    return info;
}

std::string PreviewManager::generate_preview(const std::string& file_path, const std::string& preview_dir) {
    PreviewInfo info = get_preview_info(file_path);
    
    if (!info.can_preview) {
        return "";
    }
    
    // Create preview directory if not exists
    fs::create_directories(preview_dir);
    
    std::string preview_path = preview_dir + "/" + fs::path(file_path).filename().string();
    
    // For images, just copy the file
    if (info.file_type == FileType::IMAGE) {
        try {
            fs::copy_file(file_path, preview_path, fs::copy_options::overwrite_existing);
            return preview_path;
        } catch (...) {
            return "";
        }
    }
    
    // For other types, generate appropriate preview
    // This is a placeholder implementation
    std::cout << "Generating preview for " << file_path << " using method: " << info.preview_method << std::endl;
    
    return preview_path;
}

bool PreviewManager::can_preview(const std::string& file_path) {
    PreviewInfo info = get_preview_info(file_path);
    return info.can_preview;
}

std::vector<std::string> PreviewManager::get_supported_extensions() {
    std::vector<std::string> extensions;
    for (const auto& pair : extension_map_) {
        extensions.push_back(pair.first);
    }
    return extensions;
}
