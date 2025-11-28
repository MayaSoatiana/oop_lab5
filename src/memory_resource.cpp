#include "memory_resource.h"
#include <algorithm>

MemoryResource::MemoryResource(std::size_t pool_size, 
                             std::pmr::memory_resource* upstream)
    : pool_size(pool_size), upstream(upstream) {
    memory_pool = upstream->allocate(pool_size);
}

MemoryResource::~MemoryResource() {
    upstream->deallocate(memory_pool, pool_size);
    
    for (auto& block : blocks) {
        if (block.is_used) {
            upstream->deallocate(block.address, block.size);
        }
    }
}

void* MemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    if (bytes == 0) return nullptr;

    auto it = std::find_if(blocks.begin(), blocks.end(),
        [bytes](const BlockInfo& block) {
            return !block.is_used && block.size >= bytes;
        });
    
    if (it != blocks.end()) {
        it->is_used = true;
        return it->address;
    }
    
    void* new_block = upstream->allocate(bytes, alignment);
    blocks.emplace_back(new_block, bytes);
    return new_block;
}

void MemoryResource::do_deallocate(void* ptr, std::size_t bytes, std::size_t alignment) {
    if (!ptr) return;
    
    auto it = std::find_if(blocks.begin(), blocks.end(),
        [ptr](const BlockInfo& block) {
            return block.address == ptr && block.is_used;
        });
    
    if (it != blocks.end()) {
        it->is_used = false;
    }
    (void)bytes;     
    (void)alignment;
}

bool MemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}