#pragma once

#include <string>
#include <vector>
#include <ctime>

struct RecycleItem {
    std::string item_id;
    std::string original_path;
    std::string current_path;
    std::string file_name;
    size_t size;
    time_t deleted_time;
    bool is_directory;
};

class RecycleBin {
public:
    static RecycleBin& get_instance();
    
    bool add_to_recycle(const std::string& path);
    bool restore(const std::string& item_id);
    bool restore_all();
    bool delete_permanently(const std::string& item_id);
    bool delete_all();
    std::vector<RecycleItem> list_items();
    void cleanup_old_items(int days = 30);
    size_t get_recycle_size();
    
private:
    RecycleBin();
    
    std::string get_recycle_path();
    std::string generate_item_id();
    
    std::vector<RecycleItem> items_;
    std::string recycle_path_;
};
