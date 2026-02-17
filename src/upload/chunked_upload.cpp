#include "upload/chunked_upload.h"
#include <fstream>
#include <filesystem>
#include <random>
#include <sstream>

namespace fs = std::filesystem;

ChunkedUploadManager& ChunkedUploadManager::get_instance() {
    static ChunkedUploadManager instance;
    return instance;
}

std::string generate_random_id() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    
    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << dis(gen);
    }
    return ss.str();
}

std::string ChunkedUploadManager::create_upload_session(const std::string& file_name, size_t total_size, int total_chunks) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    std::string file_id = generate_random_id();
    
    // Create session directly in the map
    UploadSession& session = upload_sessions_[file_id];
    session.file_id = file_id;
    session.file_name = file_name;
    session.total_size = total_size;
    session.total_chunks = total_chunks;
    
    // Create temp directory for chunks
    session.temp_dir = "temp_uploads/" + file_id;
    fs::create_directories(session.temp_dir);
    
    return file_id;
}

bool ChunkedUploadManager::upload_chunk(const std::string& file_id, int chunk_index, const std::vector<char>& data) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    auto it = upload_sessions_.find(file_id);
    if (it == upload_sessions_.end()) {
        return false;
    }
    
    UploadSession& session = it->second;
    {
        std::lock_guard<std::mutex> session_lock(session.mutex);
        
        // Save chunk to file
        std::string chunk_path = session.temp_dir + "/chunk_" + std::to_string(chunk_index);
        std::ofstream chunk_file(chunk_path, std::ios::binary);
        if (!chunk_file) {
            return false;
        }
        
        chunk_file.write(data.data(), data.size());
        chunk_file.close();
        
        session.received_chunks[chunk_index] = true;
    }
    
    return true;
}

bool ChunkedUploadManager::complete_upload(const std::string& file_id, const std::string& final_path) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    auto it = upload_sessions_.find(file_id);
    if (it == upload_sessions_.end()) {
        return false;
    }
    
    UploadSession& session = it->second;
    {
        std::lock_guard<std::mutex> session_lock(session.mutex);
        
        // Check if all chunks are received
        if (session.received_chunks.size() != session.total_chunks) {
            return false;
        }
        
        // Create final directory if not exists
        fs::create_directories(fs::path(final_path).parent_path());
        
        // Merge chunks
        std::ofstream final_file(final_path, std::ios::binary);
        if (!final_file) {
            return false;
        }
        
        for (int i = 0; i < session.total_chunks; ++i) {
            std::string chunk_path = session.temp_dir + "/chunk_" + std::to_string(i);
            std::ifstream chunk_file(chunk_path, std::ios::binary);
            if (!chunk_file) {
                final_file.close();
                return false;
            }
            
            final_file << chunk_file.rdbuf();
            chunk_file.close();
        }
        
        final_file.close();
        
        // Clean up temp files
        fs::remove_all(session.temp_dir);
    }
    
    upload_sessions_.erase(it);
    return true;
}

std::vector<int> ChunkedUploadManager::get_missing_chunks(const std::string& file_id) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    auto it = upload_sessions_.find(file_id);
    if (it == upload_sessions_.end()) {
        return {};
    }
    
    UploadSession& session = it->second;
    std::vector<int> missing_chunks;
    
    for (int i = 0; i < session.total_chunks; ++i) {
        if (session.received_chunks.find(i) == session.received_chunks.end()) {
            missing_chunks.push_back(i);
        }
    }
    
    return missing_chunks;
}

void ChunkedUploadManager::cancel_upload(const std::string& file_id) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    
    auto it = upload_sessions_.find(file_id);
    if (it != upload_sessions_.end()) {
        UploadSession& session = it->second;
        fs::remove_all(session.temp_dir);
        upload_sessions_.erase(it);
    }
}
