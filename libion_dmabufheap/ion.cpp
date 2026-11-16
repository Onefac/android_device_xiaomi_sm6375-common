/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "libion_dmabufheap"

#include <BufferAllocator/BufferAllocatorWrapper.h>
#include <errno.h>
#include <fcntl.h>
#include <log/log.h>
#include <unistd.h>

// Qualcomm ION heap ids and flags of the 5.4 kernel (msm_ion_ids.h / ion.h).
#define ION_QSECOM_TA_HEAP_ID 1
#define ION_QSECOM_HEAP_ID 7
#define ION_SYSTEM_HEAP_ID 25
#define ION_FLAG_CACHED 1

static BufferAllocator* GetAllocator() {
    static BufferAllocator* allocator = CreateDmabufHeapBufferAllocator();
    return allocator;
}

static const char* HeapName(unsigned int heap_mask, unsigned int flags) {
    if (heap_mask & (1U << ION_QSECOM_HEAP_ID)) return "qcom,qseecom";
    if (heap_mask & (1U << ION_QSECOM_TA_HEAP_ID)) return "qcom,qseecom-ta";
    if ((heap_mask & (1U << ION_SYSTEM_HEAP_ID)) && (flags & ION_FLAG_CACHED)) return "qcom,system";
    return "qcom,system-uncached";
}

extern "C" int ion_open() {
    // Callers only pass this fd back to ion_alloc_fd() and ion_close().
    int fd = open("/dev/null", O_RDONLY | O_CLOEXEC);
    return fd < 0 ? -errno : fd;
}

extern "C" int ion_close(int fd) {
    return close(fd) < 0 ? -errno : 0;
}

extern "C" int ion_alloc_fd(int /* fd */, size_t len, size_t /* align */, unsigned int heap_mask,
                            unsigned int flags, int* handle_fd) {
    BufferAllocator* allocator = GetAllocator();
    if (!allocator || !handle_fd) return -EINVAL;

    const char* heap = HeapName(heap_mask, flags);
    int buf_fd = DmabufHeapAlloc2(allocator, heap, len, 0);
    if (buf_fd < 0) {
        ALOGE("Failed to allocate %zu bytes from %s (heap mask 0x%x, flags 0x%x): %d", len, heap,
              heap_mask, flags, buf_fd);
        return buf_fd;
    }

    *handle_fd = buf_fd;
    return 0;
}
