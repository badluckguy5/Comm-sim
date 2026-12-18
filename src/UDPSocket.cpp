#include "UDPSocket.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <cerrno>

UDPSocket::UDPSocket()
	: socketID_(-1)
{
}

UDPSocket::~UDPSocket() {
	if (socketID_ != -1) {
		close(socketID_);
	}
}

bool UDPSocket::open() {
	if (socketID_ != -1) {
		return false;
	}

	socketID_ = socket(AF_INET, SOCK_DGRAM, 0);

	if (socketID_ == -1) {
		return false;
	}

	return true;
}

bool UDPSocket::bind(int port) {
	if (socketID_ == -1) {
		return false;
	}

	if (port < 0 || port > 65535) {
		return false;
	}

	sockaddr_in localAddress{};
	localAddress.sin_family = AF_INET;
	localAddress.sin_port = htons(port);
	localAddress.sin_addr.s_addr = htonl(INADDR_ANY);

	if (::bind(socketID_, reinterpret_cast<sockaddr*>(&localAddress), sizeof(localAddress)) == 0) {
		struct timeval timeout{};
		timeout.tv_sec = 0;
		timeout.tv_usec = 500000;

		if (setsockopt(socketID_, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) == -1) {
			return false;
		}

		return true;
	}

	return false;
}

bool UDPSocket::sendTo(const std::vector<std::uint8_t>& data, const std::string& destinationIP, int destinationPort) {
	if (socketID_ == -1) {
		return false;
	}

	if (destinationPort < 1 || destinationPort > 65535) {
		return false;
	}

	if (data.empty()) {
		return false;
	}

	sockaddr_in destinationAddress{};
	destinationAddress.sin_family = AF_INET;
	destinationAddress.sin_port = htons(destinationPort);
	if (inet_pton(AF_INET, destinationIP.c_str(), &destinationAddress.sin_addr) != 1) {
		return false;
	}

	if (::sendto(socketID_, data.data(), data.size(), 0, reinterpret_cast<sockaddr*>(&destinationAddress), sizeof(destinationAddress)) == data.size()) {
		return true;
	}

	return false;
}

bool UDPSocket::receiveFrom(std::vector<std::uint8_t>& buffer, std::size_t maxBytes) {
	if (socketID_ == -1 || maxBytes == 0) {
		return false;
	}

	buffer.resize(maxBytes);

	ssize_t messageLength = recvfrom(socketID_, buffer.data(), buffer.size(), 0, nullptr, nullptr);

	if (messageLength >= 0) {
		buffer.resize(messageLength);
		return true;
	}

	return false;
}
