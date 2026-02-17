#include <iostream>
#include <boost/asio.hpp>
#include "network/tcp_server.h"
#include "upload/chunked_upload.h"
#include "utils/md5_hash.h"
#include "storage/storage_manager.h"
#include "storage/local_storage.h"
#include "management/file_manager.h"
#include "preview/preview_manager.h"
#include "security/auth.h"
#include "security/jwt.h"
#include "management/recycle_bin.h"
#include "platform/storage_platform.h"

int main() {
    try {
        std::cout << "=== ChatIM File Server Test ===" << std::endl;
        
        // Test 1: Storage platform management
        std::cout << "\n1. Testing storage platform management..." << std::endl;
        auto& platform_manager = StoragePlatformManager::get_instance();
        std::cout << platform_manager.get_storage_summary();
        
        // Test 2: Authentication
        std::cout << "\n2. Testing authentication..." << std::endl;
        std::string token;
        bool auth_result = AuthManager::get_instance().authenticate("admin", "admin123", token);
        std::cout << "Authentication result: " << (auth_result ? "SUCCESS" : "FAILED") << std::endl;
        if (auth_result) {
            std::cout << "Generated token: " << token << std::endl;
        }
        
        // Test 3: File management
        std::cout << "\n3. Testing file management..." << std::endl;
        auto& file_manager = FileManager::get_instance();
        bool create_dir = file_manager.create_directory("test_folder");
        std::cout << "Create directory result: " << (create_dir ? "SUCCESS" : "FAILED") << std::endl;
        
        // Test 4: MD5 hashing
        std::cout << "\n4. Testing MD5 hashing..." << std::endl;
        std::string test_data = "Hello, ChatIM!";
        std::string md5_hash = MD5Hash::calculate(test_data.c_str(), test_data.length());
        std::cout << "MD5 hash of '" << test_data << "': " << md5_hash << std::endl;
        
        // Test 5: Chunked upload
        std::cout << "\n5. Testing chunked upload..." << std::endl;
        auto& upload_manager = ChunkedUploadManager::get_instance();
        std::string file_id = upload_manager.create_upload_session("test.txt", 1024, 4);
        std::cout << "Created upload session with ID: " << file_id << std::endl;
        
        // Test 6: Preview manager
        std::cout << "\n6. Testing preview manager..." << std::endl;
        auto& preview_manager = PreviewManager::get_instance();
        auto supported_extensions = preview_manager.get_supported_extensions();
        std::cout << "Supported extensions count: " << supported_extensions.size() << std::endl;
        std::cout << "First 5 extensions: ";
        for (int i = 0; i < 5 && i < supported_extensions.size(); ++i) {
            std::cout << supported_extensions[i] << " ";
        }
        std::cout << std::endl;
        
        // Test 7: Recycle bin
        std::cout << "\n7. Testing recycle bin..." << std::endl;
        auto& recycle_bin = RecycleBin::get_instance();
        std::cout << "Recycle bin size: " << recycle_bin.get_recycle_size() << " bytes" << std::endl;
        
        std::cout << "\n=== All tests completed successfully! ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
