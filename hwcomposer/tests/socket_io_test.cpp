/*
 * Copyright © 2026 CrownOS
 * SPDX-License-Identifier: MIT
 */

#include "agent/socket_io.h"

#include <gtest/gtest.h>

#include <sys/socket.h>
#include <unistd.h>

namespace {

struct socket_pair {
    socket_pair() { EXPECT_EQ(socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, fds), 0); }
    ~socket_pair() {
        close(fds[0]);
        close(fds[1]);
    }
    int fds[2] = {-1, -1};
};

} // namespace

TEST(SocketIo, ReadingStopsAtTheLimit) {
    socket_pair sockets;
    const std::vector<uint8_t> sent(10000, 0x5a);
    ASSERT_EQ(write(sockets.fds[1], sent.data(), sent.size()), static_cast<ssize_t>(sent.size()));

    std::vector<uint8_t> received(100, 0);
    EXPECT_TRUE(agent::read_available(sockets.fds[0], received, 6000));
    EXPECT_EQ(received.size(), 6000u);

    received.clear();
    EXPECT_TRUE(agent::read_available(sockets.fds[0], received, 6000));
    EXPECT_EQ(received.size(), 4100u);
}

TEST(SocketIo, EndOfStreamIsReported) {
    socket_pair sockets;
    ASSERT_EQ(write(sockets.fds[1], "abc", 3), 3);
    shutdown(sockets.fds[1], SHUT_WR);

    std::vector<uint8_t> received;
    EXPECT_FALSE(agent::read_available(sockets.fds[0], received, 6000));
    EXPECT_EQ(received.size(), 3u);
}

TEST(SocketIo, WrittenBytesLeaveTheQueue) {
    socket_pair sockets;
    std::vector<uint8_t> queued{1, 2, 3, 4};
    EXPECT_TRUE(agent::write_available(sockets.fds[0], queued));
    EXPECT_TRUE(queued.empty());
    uint8_t arrived[4] = {};
    EXPECT_EQ(read(sockets.fds[1], arrived, sizeof(arrived)), 4);
    EXPECT_EQ(arrived[3], 4);
}
