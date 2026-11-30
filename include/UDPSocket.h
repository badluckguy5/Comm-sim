#ifndef UDPSOCKET_H
#define UDPSOCKET_H

class UDPSocket {
public:
	UDPSocket();
	~UDPSocket();

	bool open();
	bool bind(int port);

private:
	int socketID_;

};

#endif
