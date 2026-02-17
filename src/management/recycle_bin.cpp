#include "management/recycle_bin.h"
#include "storage/storage_manager.h"
#include <filesystem>
#include <iostream>
#include <random>
#include <sstream>

namespace fs = std::filesystem;

RecycleBin::RecycleBin() {
    recycle_path_ = get_recycle_path();
    fs::create_directories(recycle_path_);
    
    // Load existing items
    // TODO: Implement loading from storage
}

RecycleBin& RecycleBin::get_instance() {
    static RecycleBin instance;
    return instance;
}

std::string RecycleBin::get_recycle_path() {
    return "recycle_bin";
}

std::string RecycleBin::generate_item_id() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    
    std::stringstream ss;
    for (int i = 0; i < 32; ++i) {
        ss << std::hex << dis(gen);
    }
    return ss.str();
}

bool RecycleBin::add_to_recycle(const std::string& path) {
    try {
        // Check if path exists
        if (!fs::exists(path)) {
            return false;
        }
        
        RecycleItem item;
        item.item_id = generate_item_id();
        item.original_path = path;
        item.file_name = fs::path(path).filename().string();
        item.deleted_time = time(nullptr);
        item.is_directory = fs::is_directory(path);
        item.size = 0;
        
        // Calculate size
        if (item.is_directory) {
            for (const auto& entry : fs::recursive_directory_iterator(path)) {
                if (fs::is_regular_file(entry)) {
                    item.size += fs::file_size(entry);
                }
            }
        } else {
            item.size = fs::file_size(path);
        }
        
        // Move to recycle bin
        item.current_path = recycle_path_ + "/" + item.item_id + "_" + item.file_name;
        fs::rename(path, item.current_path);
        
        items_.push_back(item);
        std::cout << "Added to recycle bin: " << item.original_path << std::endl;
        return true;
    } catch (...) {
        return false;
    }
}

bool RecycleBin::restore(const std::string& item_id) {
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (it->item_id == item_id) {
            try {
                // Create directory structure if needed
                fs::create_directories(fs::path(it->original_path).parent_path());
                
                // Restore file
                fs::rename(it->current_path, it->original_path);
                
                items_.erase(it);
                std::cout << "Restored from recycle bin: " << it->original_path << std::endl;
                return true;
            } catch (...) {
                return false;
            }
        }
    }
    return false;
}

bool RecycleBin::restore_all() {
    bool all_restored = true;
    for (const auto& item : items_) {
        if (!restore(item.item_id)) {
            all_restored = false;
        }
    }
    return all_restored;
}

bool RecycleBin::delete_permanently(const std::string& item_id) {
    for (auto it = items_.begin(); it != items_.end(); ++it) {
        if (it->item_id == item_id) {
            try {
                if (fs::exists(it->current_path)) {
                    fs::remove_all(it->current_path);
                }
                items_.erase(it);
                std::cout << "Permanently deleted: " << it->original_path << std::endl;
                return true;
            } catch (...) {
                return false;
            }
        }
    }
    return false;
}

bool RecycleBin::delete_all() {
    bool all_deleted = true;
    for (const auto& item : items_) {
        if (!delete_permanently(item.item_id)) {
            all_deleted = false;
        }
    }
    return all_deleted;
}

std::vector<RecycleItem> RecycleBin::list_items() {
    return items_;
}

void RecycleBin::cleanup_old_items(int days) {
    time_t cutoff_time = time(nullptr) - (days * 24 * 3600);
    
    for (auto it = items_.begin(); it != items_.end();) {
        if (it->deleted_time < cutoff_time) {
            delete_permanently(it->item_id);
            it = items_.erase(it);
        } else {
            ++it;
        }
    }
    
    std::cout << "Cleaned up old items in recycle bin" << std::endl;
}

size_t RecycleBin::get_recycle_size() {
    size_t total_size = 0;
    for (const auto& item : items_) {
        total_size += item.size;
    }
    return total_size;
}
