// shared_memory_manager.cpp
#include "shared_memory_manager.h"

SharedMemoryManager::SharedMemoryManager(const std::string& name, size_t size)
    : name_(name), size_(size) {
    shm_fd_ = shm_open(name_.c_str(), O_CREAT | O_RDWR, 0666);
    ftruncate(shm_fd_, size_);
    ptr_ = mmap(0, size_, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd_, 0);
    if (ptr_ == MAP_FAILED) {
        perror("mmap");
        close(shm_fd_);
    }
}

SharedMemoryManager::~SharedMemoryManager() {
    munmap(ptr_, size_);
    close(shm_fd_);
}

void SharedMemoryManager::write(const void* data, size_t size) {
    memcpy(ptr_, data, size);
}

void SharedMemoryManager::read(void* buffer, size_t size) {
    memcpy(buffer, ptr_, size);
}

void SharedMemoryManager::remove() {
    shm_unlink(name_.c_str());
}