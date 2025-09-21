// shared_memory_manager.h
#ifndef SHARED_MEMORY_MANAGER_H
#define SHARED_MEMORY_MANAGER_H

#include <sys/shm.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string>
#include <cstring>
#include <iostream>

class SharedMemoryManager {
public:
    SharedMemoryManager(const std::string& name, size_t size);
    ~SharedMemoryManager();

    void write(const void* data, size_t size);
    void read(void* buffer, size_t size);
    void remove();

private:
    std::string name_;
    int shm_fd_;
    void* ptr_;
    size_t size_;
};

#endif
