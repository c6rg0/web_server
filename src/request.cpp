#include "request.h"
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <netdb.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

Request::Request(Socket s)
    : client(std::move(s))
{}

bool Request::handler(void)
{
    // TODO: Use a vector and not a char*, and find out how much
    //  memory is required by reading the header before the
    //  payload (if it has one attached). Then converting the
    //  header to string to use with regex later.

    char buffer [8192];
    ssize_t request = ::recv(client.fd(), buffer, sizeof(buffer), 0);

    if (request == SO_ERROR){
        std::cerr << "Client disconnected" << std::endl;
        return true;
    }

    // std::cerr << buffer << std::endl;

    bool corrupt = lexer(buffer);
    return corrupt;
}

void Request::log_request(char* buffer)
{
    std::filesystem::path file_path = "/tmp/c6rg0_web_server";
    std::filesystem::create_directory(file_path);

    if (!std::filesystem::exists(file_path)) {
        std::cerr << "Error: Couldn't create debug directory!" << std::endl;
        exit(1);
    }

    std::time_t time = std::time(nullptr);
    std::string file_name = std::to_string(time) + ".http";
    file_path = file_path / file_name;
    std::ofstream file(file_path);

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file!" << std::endl;
        exit(1);
    }

    file << buffer;
    file.close();
}

bool Request::lexer(char* buffer)
{
    char* token = std::strtok(buffer, " \n\r\t");
    if (!token) {
        std::cerr << "Lexer couldn't get method" << std::endl;
        log_request(buffer);
        return true;
    }
    method = token;

    token = std::strtok(nullptr, " \n\r\t");
    if (!token) {
        std::cerr << "Lexer couldn't get target" << std::endl;
        log_request(buffer);
        return true;
    }
    target = token;

    token = std::strtok(nullptr, " \n\r\t");
    if (!token) {
        std::cerr << "Lexer couldn't get protocol" << std::endl;
        log_request(buffer);
        return true;
    }
    protocol = token;

    return false;
}
