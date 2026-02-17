#pragma once

#include <string>
#include <vector>
#include <map>
#include <mutex>

struct ChunkInfo {
    std::string file_id;
    int chunk_index;
    int total_chunks;
    size_t chunk_size;
    std::vector<char> data;
};

struct UploadSession {
    std::string file_id;
    std::string file_name;
    size_t total_size;
    int total_chunks;
    std::map<int, bool> received_chunks;
    std::string temp_dir;
    std::mutex mutex;
};

class ChunkedUploadManager {
public:
    static ChunkedUploadManager& get_instance();
    
    std::string create_upload_session(const std::string& file_name, size_t total_size, int total_chunks);
    bool upload_chunk(const std::string& file_id, int chunk_index, const std::vector<char>& data);
    bool complete_upload(const std::string& file_id, const std::string& final_path);
    std::vector<int> get_missing_chunks(const std::string& file_id);
    void cancel_upload(const std::string& file_id);
    
private:
    ChunkedUploadManager() = default;
    
    std::map<std::string, UploadSession> upload_sessions_;
    std::mutex sessions_mutex_;
};
