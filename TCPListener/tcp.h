#pragma once
#include <string>
#include <cstdint>

void establishConnection(int& fd, const std::string& ip_address, int64_t port);
