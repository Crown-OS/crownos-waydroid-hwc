/*
 * Copyright © 2026 CrownOS
 * SPDX-License-Identifier: MIT
 */

#include "agent/socket_io.h"

#include <algorithm>
#include <cerrno>
#include <cstddef>

#include <sys/socket.h>

namespace agent {
namespace {

constexpr size_t read_chunk_bytes = 4096;

} // namespace

bool read_available(int socket_fd, std::vector<uint8_t> &received, size_t limit) {
    uint8_t chunk[read_chunk_bytes];
    while (received.size() < limit) {
        const size_t wanted = std::min(sizeof(chunk), limit - received.size());
        const ssize_t count = recv(socket_fd, chunk, wanted, MSG_DONTWAIT);
        if (count > 0) {
            received.insert(received.end(), chunk, chunk + count);
            continue;
        }
        if (count < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            return true;
        }
        if (count < 0 && errno == EINTR) {
            continue;
        }
        return false;
    }
    return true;
}

bool write_available(int socket_fd, std::vector<uint8_t> &bytes) {
    size_t written = 0;
    while (written < bytes.size()) {
        const ssize_t count = send(socket_fd, bytes.data() + written, bytes.size() - written,
                                   MSG_DONTWAIT | MSG_NOSIGNAL);
        if (count > 0) {
            written += static_cast<size_t>(count);
            continue;
        }
        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            break;
        }
        return false;
    }
    bytes.erase(bytes.begin(), bytes.begin() + static_cast<std::ptrdiff_t>(written));
    return true;
}

} // namespace agent
