# Comm Sim - C++ Communications Network Simulator:

A C++ Communications Network Simulator designed to model communications between network nodes under configurable network conditions. 
The goal is to build a modular simulator that demonstrates C++ programming, network communication concepts and systems-level software development.

## Features
- Node management: Create and manage nodes independently from the network. When nodes are registered to the network, they can be managed and tracked after creation.
- Message transmission: Send messages between nodes with configurable message types and priorities.
- Simulated network conditions: Configurable packet-loss probability and transmission latency to simulate real network conditions.
- Node failure and recovery: Simulate nodes going offline and return to service.
- Heartbeat monitoring: Multithreaded and concurrent node heartbeat monitoring to track node availability.
- Timeout detection: Track missed heartbeats and identify offline nodes.
- Message serialization: Custom packet serialization/deserialization with validation. 
- UDP communication: Communicate between independently running node processes using UDP sockets.
- Interactive messaging: Send messages between processes through terminal input while receiving messages asynchronously in a separate thread
- Graceful shutdown: Coordinate receiver-thread termination using atomic state and socket receive timeouts.

## Configuration
This project currently contains two executables:
- comm_sim: Runs the original network simulation. Simulation parameters and node setup are configured in src/main.cpp
- comm_node: Runs an independently operating node process. Node IDs, local UDP ports, and destination network addresses are configured through command-line arguments.

To experiment with different network conditions:

1. Open src/main.cpp.
2. Adjust the packet-loss probability and minimum/maximum latency settings.
3. Modify the node setup as needed.
4. Rebuild the project using the instructions below.

Changes to the source code are required to change these settings; command-line configuration is a planned improvement.

## Build and Run
### Prerequisites
- A C++ compiler that supports the C++ standard used by the project
- CMake
- Git
- Linux environment for UDP socket implementation

### Build 
Clone the repository and enter the project directory: \
`git clone https://github.com/badluckguy5/Comm-sim.git` \
`cd comm-sim`

Configure and Build: \
`cmake -S . -B build` \
`cmake --build build` 

Run the simulator: \
`./build/comm_sim` 

### Run Independent Node processes
Start each node in a separate terminal:

Terminal 1 (Node 1)
`./build/comm_node --id 1 --port 5000 --dest-id 2 --dest-ip 127.0.0.1 --dest-port 5001`

Terminal 2 (Node 2)
`./build/comm_node --id 2 --port 5001 --dest-id 1 --dest-ip 127.0.0.1 --dest-port 5000 ` \
(--send-on-start argument can optionally be added to send a test message when node starts)

Both nodes can send and receive messages interactively. Type quit to exit gracefully.

## Project Structure:
Comm-sim/ \
├── include/ &emsp; &emsp;&emsp; # Header files \
├── src/ &emsp; &emsp; &emsp; &emsp;&ensp; # C++ implementation files \
├── tests/ &emsp;  &emsp; &emsp; &emsp;# Tests and test code \
├── CMakeLists.txt &emsp;# CMake build configuration \
└── README.md

## Design Goals
Comm Sim is being developed incrementally, with an emphasis on modular design, clear separation of responsibilities, and realistic communication failure scenarios.

## Planned Improvments
-Multiple destination nodes and node directory management. \
-Command-line configuration for the original network simulator. \
-Heartbeat monitoring between independently running node processes. \
-Expanded automated testing and network failure scenarios. \
-Improved error handling and runtime diagnostics.

