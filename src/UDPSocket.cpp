#include "UDPSocket.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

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
		return true;
	}

	return false;
}
