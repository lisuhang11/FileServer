# ChatIM File Server

A high-performance file server implemented in C++ with boost::asio, supporting large file uploads, real-time progress tracking, and multiple storage backends.

## Core Features

### 📤 Large File Upload
- **Chunked Upload**: Break large files into chunks for reliable transfer
- **Resume Capability**: Support for interrupted uploads
- **Instant Upload**: MD5-based duplicate detection for instant completion
- **TB-level Support**: Handle extremely large files seamlessly

### 📊 Real-time Progress
- Real-time upload progress tracking
- Precise chunk-level progress updates

### 🔌 Plugin-based Storage
- SPI mechanism for hot-swappable storage backends
- 5-minute integration for new storage platforms
- Built-in support for local storage and MinIO

### 📁 File Management
- Create, rename, move, and delete files/folders
- File sharing with secure links
- Recycle bin with auto-cleanup
- Batch operations support

### 👁️ File Preview
- Support for multiple file types:
  - Images: jpg, png, gif, webp, svg, etc.
  - Documents: pdf, doc, xlsx, pptx, etc.
  - Text/Code: txt, js, py, cpp, html, etc.
  - Audio/Video: mp4, mp3, etc.
  - Archives: zip, rar, 7z, etc.
  - DrawIO diagrams

### 🔒 Security
- JWT authentication
- Role-based permission control
- File integrity verification

## Technical Architecture

### Components
1. **Network Layer**: boost::asio-based TCP server
2. **Upload Layer**: Chunked upload and resume functionality
3. **Storage Layer**: Plugin-based storage abstraction
4. **Management Layer**: File operations and recycle bin
5. **Preview Layer**: File preview generation
6. **Security Layer**: Authentication and authorization
7. **Platform Layer**: Storage platform management

### Dependencies
- C++17
- boost::asio (networking)
- OpenSSL (MD5 hashing, JWT)
- CMake (build system)

## Build and Run

### Prerequisites
- CMake 3.16+
- Boost 1.70+
- OpenSSL

### Build Steps
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Run Server
```bash
./file_server
```

### Run Tests
```bash
./test_server
```

## Usage

### API Endpoints
- `POST /upload`: Upload files (chunked)
- `GET /download`: Download files
- `GET /preview`: Generate file previews
- `POST /auth`: User authentication
- `GET /files`: List files
- `POST /files`: Create files/folders
- `PUT /files`: Update files/folders
- `DELETE /files`: Delete files

### Configuration
- Storage platforms: Configure in `StoragePlatformManager`
- Authentication: Default credentials are admin/admin123 and user/user123
- Upload settings: Configure chunk size and temp directory

## Storage Backends

### Local Storage
- Default storage backend
- Stores files on local filesystem
- Configurable base path

### MinIO Storage
- Cloud storage integration
- S3-compatible object storage
- Configurable endpoint and credentials

## Extending

### Add New Storage Backend
1. Create a new class inheriting from `StoragePlugin`
2. Implement all required methods
3. Register with `StorageManager`
4. Activate via `StoragePlatformManager`

### Add New Preview Handler
1. Extend `PreviewManager` with new file type support
2. Implement appropriate preview generation

## Security Notes
- Change default JWT secret key in production
- Use HTTPS for secure communication
- Implement proper user management
- Set appropriate file permissions

## Performance Optimization
- Asynchronous I/O with boost::asio
- Memory-mapped file operations
- Thread pool for parallel processing
- Caching for frequently accessed files

## License
MIT
