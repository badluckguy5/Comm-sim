#ifndef UDPSOCKET_H
#define UDPSOCKET_H

#include <vector>
#include <cstdint>
#include <string>

class UDPSocket {
public:
	UDPSocket();
	~UDPSocket();

	bool open();
	bool bind(int port);
	bool sendTo(const std::vector<std::uint8_t>& data,
		const std::string& destinationIP,
		int destinationPort);

private:
	int socketID_;

};

#endif
