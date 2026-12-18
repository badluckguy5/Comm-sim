#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>
#include <cstdint>
#include <arpa/inet.h>
#include <thread>
#include <atomic>
#include <functional>
#include "Node.h"
#include "UDPSocket.h"
#include "Message.h"

void receiveMessages(UDPSocket& socket, std::atomic<bool>& receiving) {
	std::vector<std::uint8_t> receivedData;
	while (receiving) {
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

}

int main(int argc, char* argv[]) {

	int nodeId = -1;
	int port = -1;
	int destinationId = -1;
	std::string destinationIp;
	int destinationPort = -1;
	bool sendOnStart = false;
	std::atomic<bool> receiving = true;

	// --id id --port port --dest-id id --dest-ip ip --dest-port port --send-on-start
	try {
		for (int i = 1; i < argc; i++) {
			if (std::string(argv[i]) == "--id") {
				if (i == argc-1) {
					std::cerr << "No node ID provided" << std::endl;
					return 1;
				}

				if (nodeId != -1) {
					std::cerr << "Node ID already provided" << std::endl;
					return 1;
				}

				std::size_t charNum;

				try {
					nodeId = std::stoi(argv[i+1], &charNum);
				}

				catch (const std::invalid_argument&) {
					throw std::invalid_argument("Node ID must be numeric");
				}

				if (charNum != std::string(argv[i+1]).length()) {
					throw std::invalid_argument("Node ID must be numeric");
				}

				if (nodeId < 1) {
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

				catch (const std::invalid_argument&) {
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

			else if (std::string(argv[i]) == "--dest-id") {
				if (i == argc-1) {
					std::cerr << "No destination ID provided" << std::endl;
					return 1;
				}

				if (destinationId != -1) {
					std::cerr << "Destination ID already provided" << std::endl;
					return 1;
				}

				std::size_t charNum;

				try {
					destinationId = std::stoi(argv[i+1], &charNum);
				}

				catch (const std::invalid_argument&) {
					throw std::invalid_argument("Destination ID must be numeric");
				}

				if (charNum != std::string(argv[i+1]).length()) {
					throw std::invalid_argument("Destination ID must be numeric");
				}

				if (destinationId < 1) {
					throw std::out_of_range("Destination ID must be a positive integer");
				}

				i++;
			}

			else if (std::string(argv[i]) == "--dest-ip") {

				if (i == argc-1) {
					std::cerr << "No destination IP provided" << std::endl;
					return 1;
				}

				if (!destinationIp.empty()) {
					std::cerr << "Destination IP already provided" << std::endl;
					return 1;
				}

				destinationIp = argv[i+1];

				i++;
			}

			else if (std::string(argv[i]) == "--dest-port") {

				if (i == argc-1) {
					std::cerr << "No destination port provided" << std::endl;
					return 1;
				}

				if (destinationPort != -1) {
					std::cerr << "Destination port already provided" << std::endl;
					return 1;
				}

				std::size_t charNum;

				try {
					destinationPort = std::stoi(argv[i+1], &charNum);
				}

				catch (const std::invalid_argument&) {
					throw std::invalid_argument("Destination port must be numeric");
				}

				if (charNum != std::string(argv[i+1]).length()) {
					throw std::invalid_argument("Destination port number must be numeric");
				}

				if (destinationPort < 1 || destinationPort > 65535) {
					throw std::out_of_range("Destination port must be 0 < port < 65536");
				}

				i++;
			}

			else if (std::string(argv[i]) == "--send-on-start") {
				sendOnStart = true;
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

	if (nodeId == -1 || port == -1 || destinationId == -1 || destinationIp.empty() || destinationPort == -1) {
		std::cout << "Missing required argument" << std::endl;
		return 1;
	}

	if (nodeId == destinationId) {
		std::cerr << "A node cannot send messages to itself" << std::endl;
		return 1;
	}

	in_addr address{};

	if (inet_pton(AF_INET, destinationIp.c_str(), &address) != 1) {
		std::cerr << "Invalid destination IPv4 address" << std::endl;
		return 1;
	}

	std::string name = "Node-" + std::to_string(nodeId);

	Node node(nodeId, name);
	UDPSocket socket;
	bool socketOpened = socket.open();
	std::cout << "Opening socket: " << socketOpened << std::endl;
	if (!socketOpened) {
		std::cerr << "Failed to open UDP socket" << std::endl;
		return 1;
	}

	bool socketBound = socket.bind(port);
	std::cout << "Binding socket to port " << port << ": " << socketBound << std::endl;
	if (!socketBound) {
		std::cerr << "Failed to bind UDP socket" << std::endl;
		return 1;
	}

	node.start();
	std::cout << node.getName() << " ID: " << node.getId() << " listening on UDP port " << port << std::endl;

	if (sendOnStart) {
		Message startMessage(nodeId, destinationId, Message::Type::Data, Message::Priority::Normal, "Hello from " + node.getName());

		std::vector<std::uint8_t> serializedStartMessage = startMessage.serialize();

		bool startMessageSent = socket.sendTo(serializedStartMessage, destinationIp, destinationPort);

		std::cout << "Start message sent: " << startMessageSent << std::endl;
	}

	std::thread receiverThread(receiveMessages, std::ref(socket), std::ref(receiving));

	std::string input;

	while (std::getline(std::cin, input)) {
		if (input == "quit") {
			break;
		}

		Message message(nodeId, destinationId, Message::Type::Data, Message::Priority::Normal, input);
		auto serializedMessage = message.serialize();

		bool messageSent = socket.sendTo(serializedMessage, destinationIp, destinationPort);
		if (!messageSent) {
			std::cerr << "Failed to send message" << std::endl;
		}
	}

	receiving = false;
	receiverThread.join();

	return 0;
}
