#pragma once

#include <memory_resource>
#include <vector>

class MemoryResource final : public std::pmr::memory_resource {
public:
    explicit MemoryResource(std::size_t pool_size, 
                          std::pmr::memory_resource* upstream = std::pmr::get_default_resource());
    
    MemoryResource(const MemoryResource&) = delete;
    MemoryResource& operator=(const MemoryResource&) = delete;
    MemoryResource(MemoryResource&&) = delete;
    MemoryResource& operator=(MemoryResource&&) = delete;

    ~MemoryResource() override;

protected:
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

private:
    struct BlockInfo {
        void* address;
        std::size_t size;
        bool is_used;
        
        BlockInfo(void* addr, std::size_t sz, bool used = true) 
            : address(addr), size(sz), is_used(used) {}
    };
    
    void* memory_pool;
    std::size_t pool_size;
    std::vector<BlockInfo> blocks;
    std::pmr::memory_resource* upstream;
};