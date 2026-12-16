#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <cstdint>
#include "Node.h"
#include "UDPSocket.h"
#include "Message.h"

int main(int argc, char* argv[]) {

	int nodeID = -1;
	int port = -1;

	try {
		for (int i = 1; i < argc; i++) {
			if (std::string(argv[i]) == "--id") {
				if (i == argc-1) {
					std::cerr << "No node ID provided" << std::endl;
					return 1;
				}

				if (nodeID != -1) {
					std::cerr << "Node ID already provided" << std::endl;
					return 1;
				}

				std::size_t charNum;

				try {
					nodeID = std::stoi(argv[i+1], &charNum);
				}

				catch (const std::invalid_argument&) {
					throw std::invalid_argument("Node ID must be numeric");
				}

				if (charNum != std::string(argv[i+1]).length()) {
					throw std::invalid_argument("Node ID must be numeric");
				}

				if (nodeID < 1) {
					throw std::out_of_range("Node ID must be a positive integer");
				}

				i++;
			}

			else if (std::string(argv[i]) == "--port") {

				if (i == argc-1) {
					std::cerr << "No port number provided" << std::endl;
					return 1;
				}

				if (port != -1) {
					std::cerr << "Port number already provided" << std::endl;
					return 1;
				}

				std::size_t charNum;

				try {
					port = std::stoi(argv[i+1], &charNum);
				}

				catch (std::invalid_argument) {
					throw std::invalid_argument("Port must be numeric");
				}

				if (charNum != std::string(argv[i+1]).length()) {
					throw std::invalid_argument("Port number must be numeric");
				}

				if (port < 1 || port > 65535) {
					throw std::out_of_range("Port number must be 0 < port < 65536");
				}

				i++;
			}
		}
	}

	catch (const std::invalid_argument& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	catch (const std::out_of_range& e) {
		std::cerr << e.what() << std::endl;
		return 1;
	}

	if (nodeID == -1 || port == -1) {
		std::cout << "Missing required argument" << std::endl;
		return 1;
	}

	std::string name = "Node-" + std::to_string(nodeID);

	Node node(nodeID, name);
	UDPSocket socket;
	bool socketOpened = socket.open();
	bool socketbound = socket.bind(port);
	std::cout << "Opening socket: " << socketOpened << std::endl;
	if (!socketOpened) {
		std::cerr << "Failed to open UDP socket" << std::endl;
		return 1;
	}

	std::cout << "Binding socket to port " << port << ": " << socketBound << std::endl;
	if (!socketBound) {
		std::cerr << "Failed to bind UDP socket" << std::endl;
		return 1;
	}

	node.start();
	std::cout << node.getName() << " ID: " << node.getId() << " listening on UDP port " << port << std::endl;

	std::vector<std::uint8_t> receivedData;
	while (node.isRunning()) {
		receivedData.clear();

		if (socket.receiveFrom(receivedData, 1024)) {
			auto deserializedMessage = Message::deserialize(receivedData);

			if (deserializedMessage.has_value()) {
				std::cout << "Message received" << std::endl;
				std::cout << "Sender ID: " << deserializedMessage->getSenderId() << std::endl;
				std::cout << "Receiver ID: " << deserializedMessage->getReceiverId() << std::endl;
				std::cout << "Message Type: " << static_cast<int>(deserializedMessage->getType()) << std::endl;
				std::cout << "Priority: " << static_cast<int>(deserializedMessage->getPriority()) << std::endl;
				std::cout << "Content: " << deserializedMessage->getContent() << std::endl;
			}
			else {
				std::cout << "Invalid message" << std::endl;
			}
		}
	}

	return 0;
}
