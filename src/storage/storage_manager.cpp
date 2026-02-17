#include "storage/storage_manager.h"

StorageManager& StorageManager::get_instance() {
    static StorageManager instance;
    return instance;
}

bool StorageManager::register_plugin(const std::string& name, std::unique_ptr<StoragePlugin> plugin) {
    plugins_[name] = std::move(plugin);
    return true;
}

bool StorageManager::set_active_plugin(const std::string& name) {
    auto it = plugins_.find(name);
    if (it == plugins_.end()) {
        return false;
    }
    
    active_plugin_ = it->second.get();
    active_plugin_name_ = name;
    return true;
}

StoragePlugin* StorageManager::get_active_plugin() {
    return active_plugin_;
}

bool StorageManager::upload_file(const std::string& local_path, const std::string& remote_path) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->upload_file(local_path, remote_path);
}

bool StorageManager::download_file(const std::string& remote_path, const std::string& local_path) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->download_file(remote_path, local_path);
}

bool StorageManager::delete_file(const std::string& path) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->delete_file(path);
}

bool StorageManager::create_directory(const std::string& path) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->create_directory(path);
}

bool StorageManager::rename(const std::string& old_path, const std::string& new_path) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->rename(old_path, new_path);
}

bool StorageManager::move(const std::string& source, const std::string& destination) {
    if (!active_plugin_) {
        return false;
    }
    return active_plugin_->move(source, destination);
}

std::vector<std::string> StorageManager::list_files(const std::string& path) {
    if (!active_plugin_) {
        return {};
    }
    return active_plugin_->list_files(path);
}

size_t StorageManager::get_file_size(const std::string& path) {
    if (!active_plugin_) {
        return 0;
    }
    return active_plugin_->get_file_size(path);
}

std::string StorageManager::get_storage_info() {
    if (!active_plugin_) {
        return "No active storage plugin";
    }
    return active_plugin_->get_storage_info();
}

size_t StorageManager::get_used_space() {
    if (!active_plugin_) {
        return 0;
    }
    return active_plugin_->get_used_space();
}

size_t StorageManager::get_total_space() {
    if (!active_plugin_) {
        return 0;
    }
    return active_plugin_->get_total_space();
}
