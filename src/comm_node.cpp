#include <iostream>
#include <string>
#include <stdexcept>

int main(int argc, char* argv[]) {

std::cout << "Argument count: " << argc << std::endl;

	for (int i = 0; i < argc; i++) {
		std::cout << "Argument " << i << ": " << argv[i] << std:: endl;
	}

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

	return 0;
}
