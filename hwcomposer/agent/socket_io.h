/*
 * Copyright © 2026 CrownOS
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace agent {

/// Appends what the socket has to `received`, until `received` holds `limit`
/// bytes. False on EOF or a socket error.
bool read_available(int socket_fd, std::vector<uint8_t> &received, size_t limit);

/// Writes as much of `bytes` as the socket takes and erases it. False on a
/// socket error.
bool write_available(int socket_fd, std::vector<uint8_t> &bytes);

} // namespace agent
