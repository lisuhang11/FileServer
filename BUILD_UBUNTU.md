# Build Guide for Ubuntu

This guide provides step-by-step instructions for building ChatIM File Server on Ubuntu systems.

## 📋 Prerequisites

### Ubuntu 18.04+ Required

### Install Dependencies

```bash
# Update package lists
sudo apt update

# Install build tools
sudo apt install build-essential cmake

# Install Boost libraries
sudo apt install libboost-system-dev libboost-filesystem-dev

# Install OpenSSL
sudo apt install libssl-dev
```

## 🔧 Build Steps

### 1. Clone the repository
```bash
git clone <repository-url>
cd ChatIM
```

### 2. Create build directory
```bash
mkdir build
cd build
```

### 3. Run CMake
```bash
cmake ..
```

### 4. Build the project
```bash
cmake --build .
```

## 🚀 Run the Server

### Start the file server
```bash
./file_server
```

### Run the test suite
```bash
./test_server
```

## 📝 Troubleshooting

### Common Issues

#### 1. Boost version mismatch

**Error:** Could not find Boost

**Solution:** Ensure you have Boost 1.70+ installed

```bash
# Check Boost version
dpkg -l | grep libboost

# Install specific version if needed
sudo apt install libboost1.71-dev
```

#### 2. OpenSSL not found

**Error:** Could not find OpenSSL

**Solution:** Install OpenSSL development package

```bash
sudo apt install libssl-dev
```

#### 3. CMake version too old

**Error:** CMake 3.16 or higher required

**Solution:** Install newer CMake version

```bash
# Add Kitware repository
sudo apt install apt-transport-https ca-certificates gnupg software-properties-common
sudo wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc | sudo apt-key add -
sudo apt-add-repository 'deb https://apt.kitware.com/ubuntu/ bionic main'
sudo apt update

# Install CMake
sudo apt install cmake
```

## 📦 Dependencies Verification

After installation, verify the dependencies:

```bash
# Check CMake version
cmake --version

# Check Boost libraries
ldconfig -p | grep boost

# Check OpenSSL
openssl version
```

## 🎯 Expected Output

### CMake configuration
```
-- The C compiler identification is GNU 9.4.0
-- The CXX compiler identification is GNU 9.4.0
-- Check for working C compiler: /usr/bin/cc
-- Check for working C compiler: /usr/bin/cc -- works
-- Detecting C compiler ABI info
-- Detecting C compiler ABI info - done
-- Detecting C compile features
-- Detecting C compile features - done
-- Check for working CXX compiler: /usr/bin/c++
-- Check for working CXX compiler: /usr/bin/c++ -- works
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Found Boost: /usr/lib/x86_64-linux-gnu/cmake/Boost-1.71.0/BoostConfig.cmake (found suitable version "1.71.0", minimum required is "1.70") found components: system filesystem
-- Found OpenSSL: /usr/lib/x86_64-linux-gnu/libcrypto.so (found version "1.1.1f")
-- Configuring done
-- Generating done
-- Build files have been written to: /home/bob/桌面/workplace/ChatIM/build
```

### Build process
```
[ 11%] Building CXX object src/CMakeFiles/file_server_core.dir/network/tcp_server.cpp.o
[ 22%] Building CXX object src/CMakeFiles/file_server_core.dir/upload/chunked_upload.cpp.o
[ 33%] Building CXX object src/CMakeFiles/file_server_core.dir/storage/storage_manager.cpp.o
[ 44%] Building CXX object src/CMakeFiles/file_server_core.dir/storage/local_storage.cpp.o
[ 55%] Building CXX object src/CMakeFiles/file_server_core.dir/storage/minio_storage.cpp.o
[ 66%] Building CXX object src/CMakeFiles/file_server_core.dir/utils/md5_hash.cpp.o
[ 77%] Building CXX object src/CMakeFiles/file_server_core.dir/security/auth.cpp.o
[ 88%] Building CXX object src/CMakeFiles/file_server_core.dir/security/jwt.cpp.o
[100%] Linking CXX static library libfile_server_core.a
[100%] Built target file_server_core
[ 50%] Building CXX object CMakeFiles/file_server.dir/src/main.cpp.o
[100%] Linking CXX executable file_server
[100%] Built target file_server
[ 50%] Building CXX object CMakeFiles/test_server.dir/test/server_test.cpp.o
[100%] Linking CXX executable test_server
[100%] Built target test_server
```

## 📄 License

MIT
