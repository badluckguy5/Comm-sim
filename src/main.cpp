#include <iostream>
#include <thread>
#include <chrono>
#include "Node.h"
#include "Network.h"
#include "Message.h"
#include "UDPSocket.h"
#include <iomanip>
#include <vector>
#include <cstdint>


std::string priorityToString(Message::Priority priority) {
	switch (priority) {
		case Message::Priority::Low:
			return "Low";
		case Message::Priority::Normal:
			return "Normal";
		case Message::Priority::High:
			return "High";
		case Message::Priority::Urgent:
			return "Urgent";
	}

	return "";
}

int main() {
	std::cout << "//Basic Setup" << std::endl;

	/*

	Node node1(1, "Alpha");
	Node node2(2, "Bravo");

	node1.start();
	node2.start();

	Network network;
	network.setLossProbability(0.5);
	network.setLatencyRange(100, 3000);

	network.addNode(&node1);
	network.addNode(&node2);

	std::cout << "\n//Node Identification tests" << std::endl;

	Node* testNode1 = network.findNode(2);
	if (testNode1 != nullptr) {
		std::cout << "Test Node 1 Name: " << testNode1->getName() << std::endl;
	}
	else {
		std::cout << "Test Node 1 is a nullptr" << std::endl;
	}

	Node* testNode2 = network.findNode(5);
	if (testNode2 != nullptr) {
		std::cout << "Test Node 2 Name: " << testNode2->getName() << std::endl;
	}
	else {
		std::cout << "Test Node 2 is a nullptr" << std::endl;
	}

	std::cout << "Comm Simulator" << std::endl;

	std::cout << "Node " << node1.getId()
	<< ": " << node1.getName() << std::endl;

	std::cout << "Node " << node2.getId()
	<< ": " << node2.getName() << std::endl;

	std::cout << "\n//Send tests" << std::endl;

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Hello Bravo!");
	network.send(node1.getId(), node2.getId(), Message::Priority::High, "Second Message");
	network.send(node1.getId(), 5, Message::Priority::Normal, "Test Case 1");
	network.send(5, node2.getId(), Message::Priority::Normal, "Test Case 2");

	node1.stop();
	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Sender Off");
	node1.start();
	node2.stop();
	network.send(node1.getId(), node2.getId(), Message::Priority::Normal,"Receiver Off");

	std::cout << "\n//Message History" << std::endl;

	std::cout << "Node 2 received " << node2.getMessages().size() << " messages" << std::endl;

	auto messages = node2.getMessages();

	for (int i = 0; i < messages.size(); i++) {
		std::cout << "Message " << i + 1 << ":\n\t Sender: Node " << messages[i].getSenderId() 
		<< "\n\t Receiver: Node " << messages[i].getReceiverId() 
		<< "\n\t Priority: " << priorityToString(messages[i].getPriority()) 
		<< "\n\t Content: " << messages[i].getContent() << std::endl;
	}

	std::cout << "\n//Node failure tests" << std::endl;

	std::cout << "Node 1 is: " << node1.isRunning() << std::endl;
	network.failNode(1);

	std::cout << "Node 1 is: " << node1.isRunning() << std::endl;
	network.failNode(1);

	std::cout << "Node 1 is: " << node1.isRunning() << std::endl;
	network.recoverNode(1);

	std::cout << "Node 1 is: " << node1.isRunning() << std::endl;
	network.recoverNode(1);

	std::cout << "\nHeartbeat tests" << std::endl;

	node1.addKnownNode(node2.getId());

	auto health = node1.getNodeHealth(node2.getId());

	if (health) {
		std::cout << "Node 2 health record found\nOnline: " << health->online <<
		"\nMissed Heartbeats: " << health->missedHeartbeats << std::endl; 
	}

	else {
		std::cout << "Node 2 health record not found" << std::endl;
	}

	auto unknownHealth = node1.getNodeHealth(999);

	if (!unknownHealth) {
		std::cout << "Unknown node correctly returned std::nullopt" << std::endl;
	}

	else {
		std::cout << "Unknown node has a record!" << std::endl;
	}

	node2.addKnownNode(node1.getId());

	auto health2 = node2.getNodeHealth(node1.getId());

	node1.recordSuccessfulContact(2);
	health = node1.getNodeHealth(2);

	std::cout << "Node 1 successful contact to node 2: " <<
	health->online << "\nMissed Heartbeats: " << health->missedHeartbeats << std::endl;

	std::cout << std::endl;

	Message heartbeat = Message(node1.getId(), node2.getId(), Message::Type::Heartbeat);

	network.transmit(node1, node2, heartbeat);

	health = node1.getNodeHealth(2);
	health2 = node2.getNodeHealth(1);

	std::cout << "\nNode 1 status to Node 2: " << health->online <<
	"\nMissed Heartbeats: " << health->missedHeartbeats << std::endl;

	std::cout << "\nNode 2 status to Node 1: " << health2->online <<
	"\nMissed Heartbeats: " << health2->missedHeartbeats << std::endl;

	std::cout << "\n/Transmission Tests" << std::endl;

	node1.stop();

	network.transmit(node1, node2, heartbeat);

	node1.start();
	node2.stop();

	network.transmit(node1, node2, heartbeat);

	node2.start();

	network.transmit(node1, node2, heartbeat);

	network.sendHeartbeat(node1.getId(), node2.getId());

	health = node1.getNodeHealth(2);

	if (health) {
		std::cout << "Alpha's heartbeat pending for Bravo: " << std::boolalpha
                << health->heartbeatPending << "\nMissed Heartbeats: " << health->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Bravo is not registered with Alpha."
              	<< std::endl;
	}

	std::this_thread::sleep_for(std::chrono::seconds(3));

	node1.checkHeartbeatTimeout(2, std::chrono::milliseconds(2000));

	health = node1.getNodeHealth(2);

	if (health) {
		std::cout << "Alpha's heartbeat pending for Bravo: " << std::boolalpha
                << health->heartbeatPending << "\nMissed Heartbeats: " << health->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Bravo is not registered with Alpha."
              	<< std::endl;
	}

	Node node3(3, "Charlie");
	node3.start();
	network.addNode(&node3);
	node1.addKnownNode(node3.getId());

	auto health3 = node1.getNodeHealth(node3.getId());

	if (health3) {
		std::cout << "Alpha's heartbeat pending for Charlie: " << std::boolalpha
                << health3->heartbeatPending << "\nMissed Heartbeats: " << health3->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Charlie is not registered with Alpha."
              	<< std::endl;
	}

	network.sendHeartbeat(node1.getId(), node2.getId());
	network.sendHeartbeat(node1.getId(), node3.getId());
	node1.checkAllHeartbeatTimeouts(std::chrono::milliseconds(2000));

	health = node1.getNodeHealth(2);
	health3 = node1.getNodeHealth(3);

	if (health) {
		std::cout << "Alpha's heartbeat pending for Bravo: " << std::boolalpha
                << health->heartbeatPending << "\nMissed Heartbeats: " << health->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Bravo is not registered with Alpha."
              	<< std::endl;
	}

	if (health3) {
		std::cout << "Alpha's heartbeat pending for Charlie: " << std::boolalpha
                << health3->heartbeatPending << "\nMissed Heartbeats: " << health3->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Charlie is not registered with Alpha."
              	<< std::endl;
	}

	std::this_thread::sleep_for(std::chrono::seconds(3));
	node1.checkAllHeartbeatTimeouts(std::chrono::milliseconds(2000));

	health = node1.getNodeHealth(2);
	health3 = node1.getNodeHealth(3);

	if (health) {
		std::cout << "Alpha's heartbeat pending for Bravo: " << std::boolalpha
                << health->heartbeatPending << "\nMissed Heartbeats: " << health->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Bravo is not registered with Alpha."
              	<< std::endl;
	}

	if (health3) {
		std::cout << "Alpha's heartbeat pending for Charlie: " << std::boolalpha
                << health3->heartbeatPending << "\nMissed Heartbeats: " << health3->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Charlie is not registered with Alpha."
              	<< std::endl;
	}

	network.monitorNode(1);
	std::this_thread::sleep_for(std::chrono::seconds(4));

	health = node1.getNodeHealth(2);
	health2 = node2.getNodeHealth(1);
	health3 = node1.getNodeHealth(3);

	if (health) {
		std::cout << "Alpha's heartbeat pending for Bravo: " << std::boolalpha
                << health->heartbeatPending << "\nMissed Heartbeats: " << health->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Bravo is not registered with Alpha."
              	<< std::endl;
	}

	network.monitorAllNodes();
	health = node1.getNodeHealth(2);
	health2 = node2.getNodeHealth(1);
	health3 = node1.getNodeHealth(3);

	std::cout << "\nNode 1 status to Node 2: " << health->online <<
	"\nMissed Heartbeats: " << health->missedHeartbeats << std::endl;

	std::cout << "\nNode 2 status to Node 1: " << health2->online <<
	"\nMissed Heartbeats: " << health2->missedHeartbeats << std::endl;

	if (health3) {
		std::cout << "Alpha's heartbeat pending for Charlie: " << std::boolalpha
                << health3->heartbeatPending << "\nMissed Heartbeats: " << health3->missedHeartbeats
		<< std::endl;
	}

	else {
    		std::cout << "Charlie is not registered with Alpha."
              	<< std::endl;
	}

	std::cout << "\n\nRunning automated monitoring" << std::endl;

	network.startMonitoring(std::chrono::milliseconds(5000));

	std::this_thread::sleep_for(std::chrono::seconds(20));

	network.stopMonitoring();

	std::cout << "\n\nStopping automated monitoring" << std::endl;

	std::this_thread::sleep_for(std::chrono::seconds(10));

	std::cout << "\n\nTesting Second Network w/ Heartbeats" << std::endl;

	{
		Network network2;
		network2.setLossProbability(0);
		network2.setLatencyRange(100, 1000);

		network2.addNode(&node1);
		network2.addNode(&node2);

		network2.startMonitoring(std::chrono::milliseconds(500));
		std::this_thread::sleep_for(std::chrono::seconds(5));

		std::cout << "\n\nStopping second network for 3 seconds" << std::endl;

		network2.stopMonitoring();
		std::this_thread::sleep_for(std::chrono::seconds(3));

		std::cout << "\n\nStarting second network again" << std::endl;

		network2.startMonitoring(std::chrono::milliseconds(500));
		std::this_thread::sleep_for(std::chrono::seconds(5));

		std::cout << "\n\nDestroying Second network without stopping thread" << std::endl;
	}

	std::cout << "\n\nPausing to see if thread destroyed correctly" << std::endl;
	std::this_thread::sleep_for(std::chrono::seconds(5));

	health = node1.getNodeHealth(2);
	health2 = node2.getNodeHealth(1);
	health3 = node1.getNodeHealth(3);

	std::cout << "\nNode 1 status to Node 2: " << health->online <<
	"\nMissed Heartbeats: " << health->missedHeartbeats << std::endl;

	std::cout << "\nNode 2 status to Node 1: " << health2->online <<
	"\nMissed Heartbeats: " << health2->missedHeartbeats << std::endl;

	std::cout << "\nConcurrent operations tests\n" << std::endl;

	network.startMonitoring(std::chrono::milliseconds(5000));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 1");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 2");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 3");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 4");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 5");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 6");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 7");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 8");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 9");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.send(node1.getId(), node2.getId(), Message::Priority::Normal, "Concurrency test 10");
	std::this_thread::sleep_for(std::chrono::seconds(1));

	network.stopMonitoring();

	std::cout << "\n//Message Serialization test" << std::endl;

	Message serialTest = Message(node1.getId(), node2.getId(), Message::Type::Data, Message::Priority::High, "Hello");

	auto messageTest = serialTest.serialize();

	std::cout << "Serialized Packet" << std::endl;

	for (std::uint8_t byte : messageTest) {
		std::cout <<  std::hex
		<< std::uppercase
		<< std::setw(2)
		<<std::setfill('0')
		<<static_cast<int>(byte) << " ";
	}

	std::cout << std::dec << std::endl;

	std::cout << "\n//Message Deserialization test" << std::endl;

	auto deserializationTest = Message::deserialize(messageTest);

	if (deserializationTest.has_value()) {
		std::cout << "Deserialization Successful" << std::endl;

		std::cout << "Sender ID: " << deserializationTest->getSenderId() << std::endl;
		std::cout << "Receiver ID: " << deserializationTest->getReceiverId() << std::endl;
		std::cout << "Message Type: " << static_cast<int>(deserializationTest->getType()) << std::endl;
		std::cout << "Priority: " << static_cast<int>(deserializationTest->getPriority()) << std::endl;
		std::cout << "Content: " << deserializationTest->getContent() << std::endl;
	}
	else {
		std::cout << "\nDeserialization Failed" << std::endl;
	}

	auto truncatedPacket = messageTest;
	truncatedPacket.pop_back();
	truncatedPacket.pop_back();
	truncatedPacket.pop_back();

	auto invalidTypePacket = messageTest;
	invalidTypePacket[9] = 255;

	auto invalidLengthPacket = messageTest;
	invalidLengthPacket[14] = 10;

	if (!Message::deserialize(truncatedPacket).has_value()) {
		std::cout << "\nTruncated deserialization Failed" << std::endl;
	}

	if (!Message::deserialize(invalidTypePacket).has_value()) {
		std::cout << "\nInvalid Type deserialization Failed" << std::endl;
	}

	if (!Message::deserialize(invalidLengthPacket).has_value()) {
		std::cout << "\nInvalid Length deserialization Failed" << std::endl;
	}

	*/

	std::cout << "\n//Socket Tests" << std::endl;

	UDPSocket testSocket;
	std::cout << "Test socket open: " << testSocket.open() << std::endl;
	std::cout << "Test socket bind to port 5000: " << testSocket.bind(5000) << std::endl;
	std::cout << "Try opening socket again: " << testSocket.open() << std::endl;

	UDPSocket testSocket2;
	testSocket2.open();
	testSocket2.bind(5001);
	std::cout << "\nTest socket 2 created on port 5001\n" << std::endl;

	std::vector<std::uint8_t> testData = {0x01, 0x02, 0x03, 0x04};

	std::cout << "Trying to send message from socket 1 to socket 2: " << testSocket.sendTo(testData, "127.0.0.1", 5001) << std::endl;

	std::vector<std::uint8_t> receivedData;

	std::cout << "Socket 2 trying to receive message: " << testSocket2.receiveFrom(receivedData, 1024) << std::endl;

	std::cout << "Data matches: " << (receivedData == testData) << std::endl;

	for (auto byte : receivedData) {
		std::cout << static_cast<int>(byte) << " " ;
	}

	std::cout << std::endl;

	std::cout << "\n//Socket Message Test" << std::endl;

	Message socketTestMessage(1, 2, Message::Type::Data, Message::Priority::High, "Hello over UDP!");

	std::vector<std::uint8_t> serializedUDPTestMessage = socketTestMessage.serialize();

	std::cout << "Socket 1 sending serialized message: " << testSocket.sendTo(serializedUDPTestMessage, "127.0.0.1", 5001) << std::endl;

	std::vector<std::uint8_t> receivedUDPSerializedData;

	std::cout << "Socket 2 receiving serialized message: " << testSocket2.receiveFrom(receivedUDPSerializedData, 1024) << std::endl;

	auto deserializedUDPTest = Message::deserialize(receivedUDPSerializedData);

	if (deserializedUDPTest.has_value()) {
		std::cout << "Deserialization Successful" << std::endl;

		std::cout << "Sender ID: " << deserializedUDPTest->getSenderId() << std::endl;
		std::cout << "Receiver ID: " << deserializedUDPTest->getReceiverId() << std::endl;
		std::cout << "Message Type: " << static_cast<int>(deserializedUDPTest->getType()) << std::endl;
		std::cout << "Priority: " << static_cast<int>(deserializedUDPTest->getPriority()) << std::endl;
		std::cout << "Content: " << deserializedUDPTest->getContent() << std::endl;
	}
	else {
		std::cout << "\nDeserialization Failed" << std::endl;
	}


	return 0;
}



























