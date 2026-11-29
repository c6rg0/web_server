#pragma once

#include <utility>

class Socket {
public:
    explicit Socket(int fd);
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    Socket(Socket&& o) noexcept;

    int fd() const;
    ~Socket(void);

private:
    int fd_ = -1;

};

class Server {
public:
    explicit Server(void);
    void worker(void);

private:
    Socket init_socket(void);
    Socket socket;
};
